#include <stdio.h>
#include <time.h>

#define min(a,b) ((a)<(b)?(a):(b))

int main(){
    int n;
    scanf("%d",&n);
    int a[n];
    for (int i=0;i<n;i++)
        scanf("%d",a+i);

    int lg[n+1];
    lg[1]=0;
    for (int i=2;i<=n;i++)
        lg[i]=lg[i/2]+1;

    int data[n][lg[n]+1];
    for (int i=0;i<n;i++)
        data[i][0]=a[i];

    for (int k=0;k<lg[n];k++){
        int maxI=n-(1<<(k+1));
        for (int i=0;i<=maxI;i++)
            data[i][k+1]=min(data[i][k], data[i+(1<<k)][k]);
    }

    int q;
    scanf("%d",&q);
    while (q--){
        int i,j;
        scanf("%d %d",&i,&j);
        if (i==j){
            printf("%d\n",a[i]);
            continue;
        }

        int len=j-i+1;
        int k=lg[len];
        int temp=min(data[i][k], data[j+1-(1<<k)][k]);
        printf("%d\n",temp);
    }
}