#include <stdio.h>
#include <time.h>

#define ull unsigned long long
ull m;

ull Rfib(ull n){
    if (n<=1) return n;
    return (Rfib(n-1) + Rfib(n-2)) % m;
}

ull Ifib(ull n){
    if (n<=1) return n;
    
    ull a=0,b=1;
    for (ull i=1;i<n;i++){
        ull temp=b;
        b=(a+b)%m;
        a=temp;
    }
    return b;
}

int main(){
    ull n;
    scanf("%llu %llu",&n,&m);

    clock_t start = clock();
    printf("%llu\n",Rfib(n));
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Trivial Approach took %f seconds to execute.\n", time_taken);
    
    start = clock();
    printf("%llu\n",Ifib(n));
    end = clock();

    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Improved Approach took %f seconds to execute.\n", time_taken);

}

/*
50 1000000007
586268941
Trivial Approach took 81.226000 seconds to execute.
586268941
Improved Approach took 0.000000 seconds to execute.
*/