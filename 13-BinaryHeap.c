#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int arr[MAX];
    int size;
} Heap;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

#define parent(i) (i-1)/2
#define left(i) 2*i+1
#define right(i) 2*i+2

int getMax(Heap *h) {
    if (h->size == 0)
        return -1;
    return h->arr[0];
}

void heapifyUp(Heap *h, int i) {
    while (i > 0 && h->arr[parent(i)] < h->arr[i]) {
        swap(&h->arr[i], &h->arr[parent(i)]);
        i = parent(i);
    }
}
void heapifyDown(Heap *h, int i) {
    int largest = i;
    int l = left(i);
    int r = right(i);

    if (l < h->size && h->arr[l] > h->arr[largest])
        largest = l;

    if (r < h->size && h->arr[r] > h->arr[largest])
        largest = r;

    if (largest != i) {
        swap(&h->arr[i], &h->arr[largest]);
        heapifyDown(h, largest);
    }
}

void insert(Heap *h, int val) {
    if (h->size == MAX)
        return;

    int i = h->size;
    h->arr[i] = val;
    h->size++;

    heapifyUp(h, i);
}

int deleteMax(Heap *h) {
    if (h->size == 0)
        return -1;

    int max = h->arr[0];

    h->arr[0] = h->arr[h->size - 1];
    h->size--;

    if (h->size > 0)
        heapifyDown(h, 0);
    return max;
}

void buildHeap(Heap *h) {
    for (int i = h->size / 2 - 1; i >= 0; i--)
        heapifyDown(h, i);
}

void printHeap(Heap *h) {
    for (int i = 0; i < h->size; i++)
        printf("%d ", h->arr[i]);

    printf("\n");
}

int main() {
    Heap h;
    h.size = 0;

    int choice, val;

    while (1) {
        printf("\n1. Insert");
        printf("\n2. Get Maximum");
        printf("\n3. Delete Maximum");
        printf("\n4. Display");
        printf("\n5. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insert(&h, val);
                break;

            case 2:
                if (h.size > 0)
                    printf("Maximum: %d\n", getMax(&h));
                else
                    printf("Heap is empty!\n");
                break;

            case 3:
                if (h.size > 0)
                    printf("Deleted: %d\n", deleteMax(&h));
                else
                    printf("Heap is empty!\n");
                break;

            case 4:
                printHeap(&h);
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
