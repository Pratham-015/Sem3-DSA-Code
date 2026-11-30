#include <stdio.h>

int localMinimaArray(int n,int a[n]){
    if (n==0 || a[0]<a[1])
        return 0;\
    if (a[n-1]<a[n-2])
        return n-1;
    
    int l=0,r=n-1;
    while (1){
        int m=(l+r)/2;

        if (a[m]>a[m-1])
            r=m-1;
        else if (a[m]>a[m+1])
            l=m+1;
        else
            return m;
    }
    return -1;
}

int main(){
    int n;
    scanf("%d",&n);
    int a[n];
    for (int i=0;i<n;i++)
        scanf("%d",&a[i]);
    
    int x=localMinimaArray(n,a);
    printf("%d %d\n",x,a[x]);
}