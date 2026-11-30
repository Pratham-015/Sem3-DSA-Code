#include <stdio.h>
#include <stdlib.h>

int main(){
    int n;
    scanf("%d",&n);

    int array[n];
    for (int i=0;i<n;i++){
        scanf("%d",&array[i]);
    }

    int k = (n>2) ? (n-2):(0);
    printf("%d\n",array[k]);
    
    array[k] += 2;
    printf("%d\n",array[k]);
}