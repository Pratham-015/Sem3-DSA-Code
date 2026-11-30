#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define enqueue(x) q[(front++) % SIZE] = x
#define dequeue() q[(back++) % SIZE]

const int SIZE=100;

typedef struct Node {
    int v;
    struct Node *next;
} Node;

Node *newNode(int v) {
    Node *p = malloc(sizeof(Node));
    p->v = v;
    p->next = NULL;
    return p;
}

void inputGraph(Node* adj[], int n, int m){
    for (int i=0;i<=n;i++)
        adj[i] = NULL;

    for (int i=0;i<m;i++) {
        int x, y;
        scanf("%d %d", &x, &y);

        Node *p = newNode(y);
        p->next = adj[x];
        adj[x] = p;

        // Comment out for directed graph
        p = newNode(x);
        p->next = adj[y];
        adj[y] = p;
    }
}

void printGraph(Node *adj[], int n){
    for (int i=1; i<=n; i++) {
        printf("%d:", i);

        for (Node *p = adj[i]; p != NULL; p = p->next)
            printf(" %d", p->v);

        printf("\n");
    }
}

void freeGraph(Node *adj[], int n){
    for (int i=1;i<=n;i++) {
        Node *p=adj[i];
        while (p!=NULL) {
            Node *temp = p;
            p = p->next;
            free(temp);
        }
    }
}

void bfs(Node *adj[], int n, int depth[]){
    int start = 1;
    
    int q[SIZE];
    int front=0, back=0;

    enqueue( start );
    depth[start] = 0;

    while (front != back){
        int u = dequeue();
        for (Node *p = adj[u]; p != NULL; p = p->next){
            int v = p->v;
            if (depth[v]==INT_MAX){
                enqueue( v );
                depth[v] = depth[u] + 1;
            }
        }
    }
}

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    Node *adj[n+1];
    inputGraph(adj, n, m);

    int depth[n+1];
    for (int i=1;i<=n;i++)
        depth[i]=INT_MAX;

    bfs(adj, n, depth);
    
    for (int i=1;i<=n;i++){
        printf("%d ",depth[i]);
    }
    printf("\n");

    // printGraph(adj, n);
    freeGraph(adj, n);
    return 0;
}
