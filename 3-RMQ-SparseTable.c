#include <stdio.h>
#include <stdlib.h>

#define min(a,b) ((a)<(b)?(a):(b))

int** preprocess(int n,int* a, int* lg){
    lg[1]=0;
    for (int i=2;i<=n;i++)
        lg[i]=lg[i/2]+1;

    int** data=calloc(n, sizeof(int*));
    for (int i=0;i<n;i++){
        *(data+i)=calloc(lg[n]+1, sizeof(int));
        data[i][0]=a[i];
    }

    for (int k=0;k<lg[n];k++){
        int maxI=n-(1<<(k+1));
        for (int i=0;i<=maxI;i++)
            data[i][k+1]=min(data[i][k], data[i+(1<<k)][k]);
    }

    return data;
}

int query(int i,int j,int* lg,int** data){
    if (i==j)
        return data[i][0];

    int len = j-i+1;
    int k=lg[len];
    int temp=min(data[i][k], data[j+1-(1<<k)][k]);
    return temp;
}

int main(){
    int n;
    scanf("%d",&n);
    int* a = (int*) calloc(n, sizeof(int));
    for (int i=0;i<n;i++)
        scanf("%d",a+i);

    int* lg=calloc(n+1,4);
    int** data=preprocess(n,a,lg);

    int q;
    scanf("%d",&q);
    while (q--){
        int i,j;
        scanf("%d %d",&i,&j);

        int res=query(i,j,lg,data);
        printf("%d\n",res);
    }

    free(a); free(lg); free(data);
}