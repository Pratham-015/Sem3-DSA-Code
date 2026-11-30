#include <stdio.h>
#include <stdlib.h>

const int SIZE = 100;

typedef struct stack{
    int size;
    int top;
    int* list;
} Stack;

Stack* create_empty_stack(){
    Stack* st = malloc(sizeof(Stack*));

    st->size = SIZE;
    st->top = 0;
    st->list = malloc(SIZE * sizeof(int));
    return st;
}
int push(Stack* st, int x){
    if (st->top == st->size){
        // Overflow
        return -1;
    }

    st->list[ st->top++ ] = x;
}
int top(Stack* st){
    if (st->top == 0){
        // Empty stack (Underflow)
        return -2;
    }
    return st->list[st->top - 1];
}
int pop(Stack* st){
    if (st->top == 0){
        // Empty stack (Underflow)
        return -2;
    }
    return st->list[ (--st->top) ];
}

int main(){
    Stack* st = create_empty_stack();

    for (int i=0;i<5;i++){
        int x;
        scanf("%d",&x);

        push(st,x);
    }

    printf("%d ",top(st));
    pop(st);
    printf("%d ",top(st));
    printf("%d\n",st->top);

    free(st);
}