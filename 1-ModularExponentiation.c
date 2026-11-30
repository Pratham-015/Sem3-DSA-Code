#include <stdio.h>
#include <time.h>

#define ull unsigned long long
ull m;

ull TPow(ull x,ull n){
    ull res=1;
    for (ull i=0;i<n;i++){
        res=(res*x)%m;
    }
    return res; 
}

ull Pow(ull x,ull n){
    ull res=1;
    while (n){
        if (n&1) res=(res*x)%m;
        x=(x*x)%m;
        n>>=1;
    }
    return res;
}

int main(){
    ull x,n;
    scanf("%llu %llu %llu",&x,&n,&m);

    clock_t start = clock();
    printf("%llu\n",TPow(x,n));
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Trivial Approach took %f seconds to execute.\n", time_taken);
    
    start = clock();
    printf("%llu\n",Pow(x,n));
    end = clock();

    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Improved Approach took %f seconds to execute.\n", time_taken);

}

/*
2 1000000000 1000000007
140625001
Trivial Approach took 6.986000 seconds to execute.
140625001
Improved Approach took 0.000000 seconds to execute.
*/