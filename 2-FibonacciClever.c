#include <stdio.h>
#include <time.h>

#define ull unsigned long long
ull m;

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

void MatrixMultiplication(ull A[2][2],ull B[2][2]){
    ull res[2][2];
    for (int i=0;i<2;i++){
        for (int j=0;j<2;j++){
            ull tmp=0;
            for (int k=0;k<2;k++){
                tmp=(tmp+A[i][k]*B[k][j])%m;
            }
            res[i][j]=tmp;
        }
    }

    for (int i=0;i<2;i++){
        for (int j=0;j<2;j++){
            A[i][j]=res[i][j];
        }
    }
}
ull Cfib(ull n){
    if (n<=1) return n;
    
    ull mat[2][2]={{1,1},{1,0}};
    ull res[2][2]={{1,0},{0,1}};

    n--;
    while (n){
        if (n&1) MatrixMultiplication(res,mat);
        MatrixMultiplication(mat,mat);
        n>>=1;
    }
    return res[0][0];
}

int main(){
    ull n;
    scanf("%llu %llu",&n,&m);

    clock_t start = clock();
    printf("%llu\n",Ifib(n));
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Iterative Approach took %f seconds to execute.\n", time_taken);
    
    start = clock();
    printf("%llu\n",Cfib(n));
    end = clock();

    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Clever Approach took %f seconds to execute.\n", time_taken);

}

/*
100000000 1000000007
908460138
Iterative Approach took 0.624000 seconds to execute.
908460138
Clever Approach took 0.000000 seconds to execute
*/