#include <stdio.h>
#include <time.h>
typedef unsigned long long ll;

const int TIMES=100000;

int digits(ll n) {
    int d=0;
    while (n){
        d++;
        n>>=1;
    }
    return d;
}


ll multiply(ll x, ll y) {
    if (x<2 || y<2){
        if (!x || !y) return 0;
        return (x==1 ? y:x);
    }

    int n=digits(x);
    int m=digits(y);

    int k = (n>m ? n:m) / 2;
    ll B = 1ll<<k;

    ll a = x >> k;
    ll b = x & (B-1);
    ll c = y >> k;
    ll d = y & (B-1);

    ll p = multiply(a, c);
    ll q = multiply(b, d);
    ll r = multiply(a, d);
    ll s = multiply(b, c);

    return (p << (2*k)) + ((r + s) << k) + q;
}

ll karatsuba(ll x, ll y) {
    if (x<2 || y<2){
        if (!x || !y) return 0;
        return (x==1 ? y:x);
    }

    int n=digits(x);
    int m=digits(y);

    int k = (n>m ? n:m) / 2;
    ll B = 1ll<<k;

    ll a = x >> k;
    ll b = x & (B-1);
    ll c = y >> k;
    ll d = y & (B-1);

    ll p = karatsuba(a, c);
    ll q = karatsuba(b, d);
    ll r = karatsuba(a + b, c + d);

    return (p << (2*k)) + ((r - p - q) << k) + q;
}

int main() {
    ll x,y;
    scanf("%llu %llu", &x, &y);

    clock_t start = clock();
    printf("%llu\n",multiply(x, y));
    for (int i=0;i<TIMES;i++){
        multiply(x, y);
    }
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Normal Multiplication took %f seconds to execute.\n", time_taken);

    start = clock();
    printf("%llu\n",karatsuba(x, y));
    for (int i=0;i<TIMES;i++){
        karatsuba(x, y);
    }
    end = clock();
    
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Improved Multiplication took %f seconds to execute.\n", time_taken);
}
