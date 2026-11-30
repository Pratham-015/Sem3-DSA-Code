#include <stdio.h>
#include <stdlib.h>

const int SIZE = 100;

int stackOP(char op,int in){
    // in = 1 -> in-stack
    // in = 0 -> out-stack
    if (op=='+' || op=='-') return 1;
    if (op=='*' || op=='/') return 2;
    if (op=='^') return 3;

    return (op)?0:4;
}
int bpow(int a,int b){
    int res=1;
    while (b){
        if (b&1) res=res*a;
        a*=a;
        b>>=1;
    }
    return res;
}
void eval(int num[], int *ntop, char opst[], int *optop) {
    char op = opst[--(*optop)];
    int b = num[--(*ntop)];
    int a = num[--(*ntop)], c = 0;

    switch (op) {
        case '+': c = a + b; break;
        case '-': c = a - b; break;
        case '*': c = a * b; break;
        case '/': c = a / b; break;
        case '^': c = bpow(a, b); break;
    }

    num[(*ntop)++] = c;
}

int main(){
    char s[SIZE+1];
    scanf("%100s",&s);

    int num[SIZE+1];
    int ntop=0;
    char opst[SIZE+1];
    int optop=0;

    for (int i=0;s[i]!='\0';i++){
        if (s[i]=='\n') break;

        if (s[i]>='0' && s[i]<='9'){
            num[ntop++]=s[i]-'0';
            continue;
        }
        
        if (s[i]==')'){
            while (optop>0 && opst[optop-1]!='('){
                eval(num,&ntop,opst,&optop);
            }
            optop--;
            continue;
        }

        while (optop>0 && stackOP(opst[optop-1],1)>=stackOP(s[i],0)){
            eval(num,&ntop,opst,&optop);
        }
        opst[optop++]=s[i];
    }

    while (optop>0){
        eval(num,&ntop,opst,&optop);
    }

    printf("%d\n",num[0]);
}