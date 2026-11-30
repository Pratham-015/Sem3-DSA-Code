#include <stdio.h>
#include <stdlib.h>

const int SIZE = 100;

#define isEmpty() (front==bacl)
#define enqueue(x) q[(front++) % SIZE] = x
#define dequeue() q[(back++) % SIZE]
#define peek() q[(front-1+SIZE)%SIZE]
#define behind() q[back]

int main(){
    int q[SIZE];
    int front=0,back=0;

    for (int i=1;i<6;i++){
        enqueue(i);
    }

    printf("%d %d\n",peek(), behind());
}