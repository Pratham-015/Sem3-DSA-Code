#include <stdio.h>
#include <stdlib.h>

typedef struct tree_node{
    int val;
    struct tree_node* left;
    struct tree_node* right;
} Node;

typedef struct binary_tree{
    Node* root;
} Tree;

Tree* create_empty_tree(){
    Tree* tree = malloc(sizeof(Tree));
    tree->root = NULL;
    return tree;
}
Node* create_empty_node(int val){
    Node* node = malloc(sizeof(Node));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert(Node* root, int x){
    if (root->val < x){
        if ( !root->right){
            root->right = create_empty_node(x);
        }
        else{
            insert(root->right, x);
        }
    }
    else if (root->val > x){
        if ( !root->left){
            root->left = create_empty_node(x);
        }
        else{
            insert(root->left, x);
        }
    }
}
void insert_tree(Tree* tree, int x){
    Node *root = tree->root;
    if ( !root ){
        tree->root = create_empty_node(x);
    }
    else{
        insert(root, x);
    } 
}


bool search(Node *root, int x){
    if (!root) return false;

    if (root->val < x){
        return search(root->right, x);
    }
    else if (root->val > x){
        return search(root->left, x);
    }
    return true;
}


int main(){
    Tree* tree = create_empty_tree();

    int n;
    scanf("%d",&n);

    for (int i=0;i<n;i++){
        int x;
        scanf("%d",&x);

        insert_tree(tree, x);
    }

    bool f = search(tree->root, 4);
    if (f){
        printf("Found 4 in tree\n");
    }
    else{
        printf("Not found 4 in tree\n");
    }

    free(tree);
}