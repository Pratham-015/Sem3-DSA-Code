#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int u, v, w;
} Edge;

Edge edges[MAX * MAX];
int parent[MAX], rank[MAX];

int compare(const void *a, const void *b) {
    Edge *e1 = (Edge *)a;
    Edge *e2 = (Edge *)b;
    return e1->w - e2->w;
}

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unite(int x, int y) {
    x = find(x);
    y = find(y);

    if (x == y) return;

    if (rank[x] < rank[y])
        parent[x] = y;
    else if (rank[x] > rank[y])
        parent[y] = x;
    else {
        parent[y] = x;
        rank[x]++;
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d",
              &edges[i].u,
              &edges[i].v,
              &edges[i].w);
    }

    qsort(edges, m, sizeof(Edge), compare);

    int total = 0, cnt = 0;

    printf("Edges in MST:\n");

    for (int i = 0; i < m && cnt < n - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (find(u) != find(v)) {
            unite(u, v);
            printf("%d %d : %d\n", u, v, w);
            total += w;
            cnt++;
        }
    }

    if (cnt != n - 1)
        printf("MST does not exist (graph is disconnected).\n");
    else
        printf("Total MST weight = %d\n", total);

    return 0;
}
