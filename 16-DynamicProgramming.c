#include <stdio.h>
#include <stdlib.h>

#define max(a,b) (a)>(b) ? (a) : (b)

int main(){
    int n;
    scanf("%d",&n);

    int arr[n+1];
    for (int i=1;i<=n;i++)
        scanf("%d",arr+i);

    int dp[n+1];
    dp[0] = 0;
    for (int i = 1; i <= n; i++){
        int q = -1;
        for (int j = 1; j <= i; j++){
            q = max(q, arr[j] + dp[i - j]);
        }
        dp[i] = q;
    }

    printf("%d\n", dp[n]);

}