#include <stdio.h>
#include <stdlib.h>

const int SIZE = 100;

#define isEmpty() (n==0)
#define push(x) ((n < SIZE) ? st[n++] = x : -1 )
#define top() (isEmpty() ? -2 : st[n-1])
#define pop() (isEmpty() ? -2 : st[--n])

int main(){
    int st[SIZE];
    int n=0;

    for (int i=0;i<5;i++){
        int x;
        scanf("%d",&x);

        push(x);
    }

    printf("%d ",top());
    pop();
    printf("%d ",top());

}