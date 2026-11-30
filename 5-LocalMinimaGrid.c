#include <stdio.h>
#include <stdlib.h>

int* localMinimaGrid(int** a, int x1, int x2, int y1, int y2){
    int x=(x1+x2)/2, y=(y1+y2)/2;

    int mn=a[x][y1];
    int h=x,k=y1;
    for (int i=y1+1;i<=y2;i++){
        if (mn>a[x][i]){
            mn=a[x][i];
            k=i;
        }
    }
    for (int i=x1;i<=x2;i++){
        if (mn>a[i][y]){
            mn=a[i][y];
            h=i; k=y;
        }
    }

    int quad=0, flag=0;
    if (h==x){
        if (h>x1 && a[h][k]>a[h-1][k]){
            if (k>y) quad=1;
            else quad=2;
        }
        else if (h<x2 && a[h][k]>a[h+1][k]){
            if (k>y) quad=4;
            else quad=3;
        }
        else
            flag=1;
    }
    else{
        if (k<y2 && a[h][k]>a[h][k+1]){
            if (h>x) quad=4;
            else quad=1;
        }
        else if (k>y1 && a[h][k]>a[h][k-1]){
            if (h>x) quad=3;
            else quad=2;
        }
        else
            flag=1;
    }

    if (flag){
        int* res=malloc(2*sizeof(int));
        res[0]=h;
        res[1]=k;
        return res;
    }

    switch (quad){
        case 1:
            return localMinimaGrid(a,x+1,x2,y1,y-1);
        case 2:
            return localMinimaGrid(a,x1,x-1,y1,y-1);
        case 3:
            return localMinimaGrid(a,x1,x-1,y+1,y2);
        case 4:
            return localMinimaGrid(a,x+1,x2,y+1,y2);
    }
}

int main(){
    int n,m;
    scanf("%d %d",&m,&n);

    int** a=malloc(m*sizeof(int*));
    for (int i=0;i<m;i++){
        *(a+i)=malloc(n*sizeof(int));
        for (int j=0;j<n;j++)
            scanf("%d",*(a+i)+j);
    }
    
    int* res=localMinimaGrid(a,0,m-1,0,n-1);
    printf("( %d , %d ) = %d\n",res[0], res[1], a[res[0]][res[1]]);

    free(a); free(res);
}