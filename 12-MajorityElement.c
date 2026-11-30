#include <stdio.h>
#include <stdlib.h>

int main(){
    int n;
    scanf("%d",&n);

    int arr[n];
    for (int i=0;i<n;i++)
        scanf("%d",arr+i);

    int cand, cnt = 0;
    for (int i=0;i<n;i++){
        if (cnt == 0) cand = arr[i];

        if (cand == arr[i]) cnt++;
        else cnt--;
    }

    cnt = 0;
    for (int i = 0; i < n; i++)
        if (cand == arr[i]) cnt++;

    if (cnt > n/2)
        printf("Majority element is %d\n",cand);
    else
        printf("No majority element exists\n");
}