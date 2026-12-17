#include <stdio.h>
#include <stdlib.h>


typedef struct {
    int u, v, w;
}edge;

typedef struct {
    int parent[100];
    int depth[100];
}Set;

edge edges[100];
edge tree[100];

int edgec = 0;
int treec = 0;

void add(int u, int v, int w) {
    edges[edgec].u = u;
    edges[edgec].v = v;
    edges[edgec].w = w;
    edgec++;
}

int compare(const void* a, const void* b) {
    edge* edgeA = (edge*)a;
    edge* edgeB = (edge*)b;
    return edgeA->w - edgeB->w;
}

void Initialization(Set* ds, int n) {
    for (int i = 1; i <= n; i++) {
        ds->parent[i] = i;
        ds->depth[i] = 0;
    }
}

int findSet(Set* ds, int u) {
    if (ds->parent[u] != u) {
        ds->parent[u] = findSet(ds, ds->parent[u]);
    }
    return ds->parent[u];
}

void unionset(Set* ds, int u, int v) {
    int rootU = findSet(ds, u);
    int rootV = findSet(ds, v);

    if (rootU != rootV) {
        if (ds->depth[rootU] > ds->depth[rootV]) {
            ds->parent[rootV] = rootU;
        }
        else if (ds->depth[rootU] < ds->depth[rootV]) {
            ds->parent[rootU] = rootV;
        }
        else {
            ds->parent[rootV] = rootU;
            ds->depth[rootU]++;
        }
    }
}

void kruskal(int n) {
    qsort(edges, edgec, sizeof(edge), compare);

    Set ds;
    Initialization(&ds, n);

    for (int i = 0; i < edgec; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if (findSet(&ds, u) != findSet(&ds, v)) {
            tree[treec++] = edges[i];
            unionset(&ds, u, v);
        }
    }
}

void printtree() {
    printf("mst:\n");
    for (int i = 0; i < treec; i++) {
        printf("%d - %d: %d\n", tree[i].u, tree[i].v, tree[i].w);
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

    kruskal(n);
    printtree();

    return 0;
}