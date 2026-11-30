#include <stdio.h>
#include <stdlib.h>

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

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    Node *adj[n+1];
    inputGraph(adj, n, m);

    printGraph(adj, n);
    freeGraph(adj, n);
    return 0;
}
