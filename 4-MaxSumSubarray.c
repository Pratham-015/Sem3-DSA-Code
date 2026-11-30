#include <stdio.h>
#include <time.h>

int PrefixSum(int n,int* a){
    int pSum[n+1];
    pSum[0]=0;
    for (int i=0;i<n;i++)
        pSum[i+1]=pSum[i]+a[i];

    int res=0;
    for (int i=0;i<n;i++){
        for (int j=i;j<n;j++){
            int sum=pSum[j+1]-pSum[i];
            if (sum>res)
                res=sum;
        }
    }
    return res;
}

int dp(int n,int* a){
    int s[n];
    s[0]=a[0];

    int res=s[0];
    for (int i=1;i<n;i++){
        if (s[i-1]>0)
            s[i]=s[i-1]+a[i];
        else
            s[i]=a[i];

        if (s[i]>res)
            res=s[i];
    }
    return res;
}

int main(){
    int n;
    scanf("%d",&n);
    int a[n];
    for (int i=0;i<n;i++)
        scanf("%d",a+i);

    clock_t start = clock();
    printf("%d\n",PrefixSum(n,a));
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Prefix Sum Approach took %f seconds to execute.\n", time_taken);
    
    start = clock();
    printf("%d\n",dp(n,a));
    end = clock();

    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Clever Approach took %f seconds to execute.\n", time_taken);

}