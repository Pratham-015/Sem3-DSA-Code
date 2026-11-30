#include <stdio.h>
#include <stdbool.h>

int main(){
    int n,m;
    scanf("%d %d",&n, &m);

    // Adjacency matrix
    bool adj[n+1][n+1];
    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++){
            adj[i][j] = 0;
        }
    }

    for (int i=0;i<m;i++){
        int x,y;
        scanf("%d %d",&x ,&y);
        adj[x][y] = 1;
        // Comment below line for directed graph
        // adj[y][x] = 1; 
    }

    for (int i=1;i<=n;i++){
        for (int j=1;j<=n;j++){
            printf("%d ",adj[i][j]);
        }
        printf("\n");
    }
}