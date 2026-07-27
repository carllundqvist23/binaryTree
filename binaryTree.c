#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define max(left, right) ((left) > (right) ? (left) : (right))

struct Tree{
    int data;
    struct Tree *left;
    struct Tree *right;
};

struct Tree* constructorTree(int value){
    struct Tree* root = malloc(sizeof(struct Tree));
    root->data = value;
    root->left = NULL;
    root->right = NULL;

    return root;
}

struct Tree* addToTree(struct Tree* tree, int value){
    if(tree == NULL){
        tree = constructorTree(value);
    }
    else if(value < tree->data){
        tree->left = addToTree(tree->left, value);
    }
    else if(value > tree->data){
        tree->right = addToTree(tree->right, value);
    }
    return tree;
}

bool contains(struct Tree* tree, int value){
    if(tree == NULL){
        return false;
    }
    else if(value == tree->data){
        return true;
    }
    else if(value < tree->data){
        return contains(tree->left, value);
    }
    else{
        return contains(tree->right, value);
    }    
}

int depth(struct Tree* t){
    if(t == NULL){
        return 0;
    }
    else{
        return 1 + max(depth(t->left), depth(t->right));
    }
}

bool unbalanced(struct Tree* t){
    if(t == NULL){
        return false;
    }
    if(unbalanced(t->left) || unbalanced(t->right)){
        return true;
    }
    int leftDepth = depth(t->left);
    int rightDepth = depth(t->right);
    int difference = rightDepth - leftDepth;
    if(difference <= 1 && difference >= -1){
        return false;
    }
    else{
        return true;
    }
}

void printInOrder(struct Tree* t){
    if(t == NULL){
        return;
    }
    printInOrder(t->left);
    printf("%d \n", t->data);
    printInOrder(t->right);
}

void destroyTree(struct Tree* t){
    if(t == NULL){
        return;
    }
    destroyTree(t->left);
    destroyTree(t->right);
    free(t);
}

struct Tree* createTree(){
    struct Tree* t = NULL;
    t = addToTree(t, 4);
    addToTree(t, 2);
    addToTree(t, 6);
    addToTree(t, 1);
    addToTree(t, 5);
    addToTree(t, 7);
    addToTree(t, 3);
    return t;
}

int main(){
    struct Tree* t = createTree();
    printInOrder(t);
    if(unbalanced(t)){
        printf("Obalanserat");
    }
    else{
        printf("Balanserat\n");
    }
}