#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int v;
    int w;
} Edge;

typedef struct {
    Edge edges[100];
    int size;
} List;

List graph[100];
int sp[100];
int visited[100];

void add(int u, int v, int w) {
    graph[u].edges[graph[u].size].v = v;
    graph[u].edges[graph[u].size].w = w;
    graph[u].size++;

    graph[v].edges[graph[v].size].v = u;
    graph[v].edges[graph[v].size].w = w;
    graph[v].size++;
}

int Min(int n) {
    int minsp = 999999;
    int minn = -1;
    for (int i = 1; i <= n; i++) {
        if (!visited[i] && sp[i] < minsp) {
            minsp = sp[i];
            minn = i;
        }
    }
    return minn;
}

void dijkstra(int sn, int n) {
    for (int i = 1; i <= n; i++) {
        sp[i] = 999999;
        visited[i] = 0;
    }
    sp[sn] = 0;

    for (int i = 1; i <= n; i++) {
        int u = Min(n);
        if (u == -1) break;

        visited[u] = 1;

        for (int j = 0; j < graph[u].size; j++) {
            int v = graph[u].edges[j].v;
            int weight = graph[u].edges[j].w;

            if (!visited[v] && sp[u] != 999999 && sp[u] + weight < sp[v]) {
                sp[v] = sp[u] + weight;
            }
        }
    }
}

void printdis(int n) {
    printf("1까지 최단거리:\n");
    for (int i = 1; i <= n; i++) {
        if (sp[i] == 999999) {
            printf("Node %d: INF\n", i);
        }
        else {
            printf("Node %d: %d\n", i, sp[i]);
        }
    }
}
int main() {
    int n = 16;

    add(1, 2, 3);
    add(1, 5, 2);
    add(2, 3, 1);
    add(2, 6, 5);
    add(3, 4, 4);
    add(3, 7, 1);
    add(4, 8, 6);
    add(5, 6, 1);
    add(5, 9, 3);
    add(6, 7, 5);
    add(6, 10, 4);
    add(7, 8, 8);
    add(7, 11, 2);
    add(8, 12, 6);
    add(9, 10, 2);
    add(9, 13, 2);
    add(10, 11, 4);
    add(10, 14, 6);
    add(11, 12, 6);
    add(11, 15, 4);
    add(12, 16, 4);
    add(13, 14, 3);
    add(14, 15, 5);
    add(15, 16, 7);


    dijkstra(1, n);
    printdis(n);

    return 0;
}