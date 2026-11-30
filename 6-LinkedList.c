#include <stdio.h>
#include <stdlib.h>

typedef struct list_node{
    int val;
    struct list_node* next;
    struct list_node* prev;
} Node;

typedef struct linked_list{
    Node* head;
    Node* tail;
} List;

List* create_empty_list(){
    List* list = malloc(sizeof(List));
    list->head = NULL;
    list->tail = NULL;
    return list;
}
Node* create_empty_node(int val){
    Node* node = malloc(sizeof(Node));
    node->val = val;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void insert_at_head(List* list, Node* node){
    if ( !list->head ){
        list->head = node;
        list->tail = node;
        return ;
    }

    Node* head = list->head;
    list->head = node;

    node->next = head;
    head->prev = node;
}
void insert_at_tail(List* list, Node* node){
    if ( !list->tail ){
        list->head = node;
        list->tail = node;
        return ;
    }

    Node* tail = list->tail;
    list->tail = node;

    node->prev = tail;
    tail->next = node;
}

Node* search_node(List* list, int x){
    Node* tmp = list->head;

    while (tmp){
        if (tmp->val == x) return tmp;
        tmp = tmp->next;
    }
    return NULL;
}
void delete_node(List* list, Node* node){
    if (list->head == node && list->tail == node){
        list->head = NULL;
        list->tail = NULL;
    }
    else if (list->head == node){
        list->head = node->next;
        list->head->prev = NULL;
    }
    else if (list->tail == node){
        list->tail = node->prev;
        list->tail->next = NULL;
    }
    else{
        Node* prev = node->prev;
        Node* next = node->next;

        prev->next = next;
        next->prev = prev;
    }

    free(node);
}

void print_list(List* list){
    Node* tmp = list->head;

    while (tmp){
        if (tmp->next) printf("%d ", tmp->val);
        else printf("%d", tmp->val);
        tmp = tmp->next;
    }
    printf("\n");
}

int main(){
    List* list = create_empty_list();

    int n;
    scanf("%d",&n);

    for (int i=0;i<n;i++){
        int x;
        scanf("%d",&x);

        Node* node = create_empty_node(x);
        insert_at_tail(list, node);
    }

    Node* key = search_node(list, 3);
    if (key){
        printf("Found 3\n");
    }
    else{
        printf("Not Found 3\n");
    }

    Node* del = search_node(list, 4);
    delete_node(list, del);
    print_list(list);

    free(list);
}