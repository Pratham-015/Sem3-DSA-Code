#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int binarySearch(int *a, int n,int key){
    int lo=0, hi=n;
    while (lo<hi){
        int mi=lo+(hi-lo)/2;
        if (a[mi]>key){
            hi=mi;
        }
        else{
            lo=mi+1;
        }
    }
    return lo;
}

void merge(int *a, int n, int k){
    int *b=calloc(n,sizeof(int));

    int l=0,r=k;
    int cur=0;
    while (l<k || r<n){
        int x=(l<k ? a[l]:INT_MAX);
        int y=(r<n ? a[r]:INT_MAX);

        if (x<y){
            b[cur++]=a[l++];
        }
        else{
            b[cur++]=a[r++];
        }
    }

    for (int i=0;i<n;i++){
        a[i]=b[i];
    }
    free(b);
}

int inversions(int *a, int n){
    if (n<=1) return 0;
    
    int k=n/2;
    int c1=inversions(a,k);
    int c2=inversions(a+k,n-k);

    int c3=0;
    for (int i=k;i<n;i++){
        c3+=k-binarySearch(a,k,a[i]);
    }

    merge(a,n,k);
    return c1+c2+c3;
}

int main(){
    int n;
    scanf("%d",&n);

    int a[n];
    for (int i=0;i<n;i++){
        scanf("%d",a+i);
    }

    int x=inversions(a,n);
    printf("%d",x);
}