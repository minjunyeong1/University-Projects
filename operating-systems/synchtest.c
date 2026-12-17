#include <types.h>
#include <kern/errno.h>
#include <lib.h>
#include <thread.h>
#include <synch.h>
#include <test.h>
#include <clock.h>
#include <uio.h>
#include <vfs.h>
#include <vnode.h>
#include <kern/fcntl.h>
#include <clock.h>

#define CARS 32
#define LOG_BUFSZ 32768

enum quadrant { SW = 0, SE = 1, NE = 2, NW = 3 };
static const char *qname[4] = { "SW", "SE", "NE", "NW" };

struct fifo_lock {
    struct lock *inner_lock;
    struct cv *queue;
    volatile int busy;
};

static struct fifo_lock q_fifo[4];
static struct lock *print_lock;
static struct semaphore *done_sem;

static char *logbuf = NULL;
static size_t log_used = 0;

static inline const char *turnstr(int len) {
    switch (len) {
        case 1: return "RIGHT";
        case 2: return "STRAIGHT";
        case 3: return "LEFT";
        default: return "UNKNOWN";
    }
}



static const uint8_t Paths[4][4][3] = {
  { {SW},{SW, SE, 0},{SW, SE, NE},{0} }, 
  { {0},{SE},{SE, NE, 0},{SE, NE, NW} },
  { {NE, SE, SW},{0},{NE},{NE, NW} },
  { {NW, SW, 0},{NW, SW, SE},{0},{NW} }
};


static const uint8_t Path_cost[4][4] = {
  {1, 2, 3, 0},
  {0, 1, 2, 3},
  {3, 0, 1, 2},
  {2, 3, 0, 1}
};

static void
fifo_lock_acquire(struct fifo_lock *fl)
{
    lock_acquire(fl->inner_lock);
    while (fl->busy)
        cv_wait(fl->queue, fl->inner_lock);
    fl->busy = 1;
    lock_release(fl->inner_lock);
}

static void
fifo_lock_release(struct fifo_lock *fl)
{
    lock_acquire(fl->inner_lock);
    fl->busy = 0;
    cv_signal(fl->queue, fl->inner_lock);
    lock_release(fl->inner_lock);
}

static void
logcar(unsigned long id, char tag,
       const char *from, const char *to,
       const char *turn, const char *qstr)
{
    char line[128];
    size_t len = snprintf(line, sizeof(line),
        "[%-2lu] %c %s->%s (%c)%s%s\n",
        id, tag, from, to, turn[0],
        qstr ? " " : "", qstr ? qstr : "");

    lock_acquire(print_lock);
    if (log_used + len < LOG_BUFSZ) {
        memcpy(logbuf + log_used, line, len);
        log_used += len;
    }
    lock_release(print_lock);
}

static void
car_thread(void *unused, unsigned long id)
{
    (void)unused;
    int f, t, len;
    const uint8_t *path;

    do {
        f = random() % 4;
        t = random() % 4;
        path = Paths[f][t];
        len = Path_cost[f][t];
    } while (len == 0);

    const char *fs = qname[path[0]];
    const char *ts = qname[path[len - 1]];
    const char *tr = turnstr(len);

    uint8_t sorted[3];
    for (int i = 0; i < len; i++) sorted[i] = path[i];
    for (int i = 0; i < len - 1; i++) {
        for (int j = i + 1; j < len; j++) {
            if (sorted[i] > sorted[j]) {
                uint8_t tmp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = tmp;
            }
        }
    }

    for (int i = 0; i < len; i++) {
        logcar(id, 'R', fs, ts, tr, qname[sorted[i]]);
        fifo_lock_acquire(&q_fifo[sorted[i]]);
        logcar(id, 'A', fs, ts, tr, qname[sorted[i]]);
    }

    clocksleep(0.01);

    for (int i = 0; i < len; i++) {
        logcar(id, 'L', fs, ts, tr, qname[sorted[i]]);
        fifo_lock_release(&q_fifo[sorted[i]]);
    }

    V(done_sem);
    thread_exit();
}

static void
init_sync(void)
{
    for (int i = 0; i < 4; i++) {
        q_fifo[i].inner_lock = lock_create(qname[i]);
        q_fifo[i].queue = cv_create(qname[i]);
        q_fifo[i].busy = 0;
    }
    if (!print_lock) print_lock = lock_create("printlock");
    if (!done_sem) done_sem = sem_create("donesem", 0);
    if (!logbuf) logbuf = kmalloc(LOG_BUFSZ);
}

int
semtest(int argc, char **argv)
{
    (void)argc; (void)argv;
    init_sync();

    for (unsigned long i = 0; i < CARS; i++) {
        if (thread_fork("car", NULL, car_thread, NULL, i))
            panic("fork fail");
    }

    for (int i = 0; i < CARS; i++) P(done_sem);

    struct vnode *vn;
    char path[] = "intersection.log";
    if (vfs_open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600, &vn) == 0) {
        struct iovec iov;
        struct uio ku;
        uio_kinit(&iov, &ku, logbuf, log_used, 0, UIO_WRITE);

        if (VOP_WRITE(vn, &ku))
            kprintf("log write error\n");
        vfs_close(vn);
        kprintf("All cars passed. Log saved to /%s\n", path);
    } else {
        kprintf("log open failed\n");
    }

    return 0;
}

int locktest(int a, char **b) { (void)a; (void)b; return 0; }
int cvtest(int a, char **b) { (void)a; (void)b; return 0; }
int cvtest2(int a, char **b) { (void)a; (void)b; return 0; }
