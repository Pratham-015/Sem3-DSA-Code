#include <stdio.h>

#define MAX 100
#define INF 1000000000

int graph[MAX][MAX];

void prim(int n) {
    int key[MAX], parent[MAX], visited[MAX];

    for (int i = 0; i < n; i++) {
        key[i] = INF;
        parent[i] = -1;
        visited[i] = 0;
    }

    key[0] = 0;

    int total = 0;

    for (int count = 0; count < n; count++) {

        // Find unvisited vertex with minimum key
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || key[i] < key[u])) {
                u = i;
            }
        }

        if (u == -1 || key[u] == INF) {
            printf("MST does not exist (graph is disconnected).\n");
            return;
        }

        visited[u] = 1;
        total += key[u];

        // Update adjacent vertices
        for (int v = 0; v < n; v++) {
            if (graph[u][v] != INF &&
                !visited[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("Edges in MST:\n");

    for (int i = 1; i < n; i++) {
        printf("%d -- %d : %d\n",
               parent[i], i, graph[i][parent[i]]);
    }

    printf("Total MST weight = %d\n", total);
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    // Initialize adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = INF;
        }
    }

    for (int i = 0; i < n; i++)
        graph[i][i] = 0;

    // Read undirected edges
    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);

        graph[u][v] = w;
        graph[v][u] = w;
    }

    prim(n);

    return 0;
}