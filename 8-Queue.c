#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

const int SIZE = 100;

typedef struct queue{
    int front;
    int back;

    int *list;
} Queue;

Queue* create_empty_queue(){
    Queue* q = malloc(sizeof(Queue*));

    q->front = 0;
    q->back = 0;

    q->list = malloc(SIZE * sizeof(int));
    return q;
}

int enqueue(Queue* q, int x){
    if ( (q->front + 1) % SIZE == q->back ){
        return -1; // Overflow
    } 

    q->list[q->front] = x;
    q->front = (q->front + 1) % SIZE;
    return 0;
}

int dequeue(Queue *q){
    if (q->front == q->back){
        return -2; // Underflow
    }
    q->back = (q->back + 1) % SIZE;
}

bool isEmpty(Queue *q){
    return q->front == q->back;
}

int peek(Queue *q){
    if (isEmpty(q)){
        return -2; // Underflow
    }
    return q->list[ (q->front - 1 + SIZE) % SIZE];
}
int behind(Queue *q){
    if (isEmpty(q)){
        return -2; // Underflow
    }
    return q->list[q->back % SIZE];
}

int main(){
    Queue *q = create_empty_queue();

    for (int i=1;i<6;i++){
        enqueue(q,i);
    }

    printf("%d %d\n",peek(q),behind(q));

    free(q);
}