#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define max(left, right) ((left) > (right) ? (left) : (right))

struct Tree{
    int data;
    int height;
    struct Tree *left;
    struct Tree *right;
};

struct Tree* constructorTree(int value){
    struct Tree* root = malloc(sizeof(struct Tree));
    root->data = value;
    root->height = 1;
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

bool contains(const struct Tree* tree, int value){
    while(tree != NULL){
        if(value < tree->data){
            tree = tree->left;
        }
        else if(value > tree->data){
            tree = tree->right;
        }
        else{
            return true;
        }
    }
    return false; 
}

int depth(struct Tree* t){
    if(t == NULL){
        return 0;
    }
    else{
        t->height = 1 + max(depth(t->left), depth(t->right));
        return t->height;
    }
}

bool leftHigherThanRight(struct Tree* left, struct Tree* right){
    if(left == NULL){
        return false;
    }
    else if(right == NULL){
        return true;
    }
    return left->height > right->height;
}

int heightHelpFunction(struct Tree * t){
    if(t == NULL){
        return 0;
    }
    else{
        return t->height;
    }
}

struct Tree* updateHeight(struct Tree* t){
    t->height = 1 + max(heightHelpFunction(t->left), heightHelpFunction(t->right));
    return t;
}


struct Tree* rotateLeft(struct Tree* t){
    struct Tree* t2 = t->right;
    t->right = t->right->left;
    t2->left = t;
    t = updateHeight(t);
    t2 = updateHeight(t2);
    return t2;
}

struct Tree * rotateRight(struct Tree * t){
    struct Tree* t2 = t->left;
    t->left = t->left->right;
    t2->right = t;
    t = updateHeight(t);
    t2 = updateHeight(t2);
    return t2;
}

void printInTree(struct Tree * t){
    if(t == NULL){
        return;
    }
    printf("%d\n", t->data);
    printInTree(t->left);
    printInTree(t->right);
}

int heightDifference(struct Tree * left, struct Tree * right){
    int leftHeight;
    int rightHeight;
    if(left == NULL){
        leftHeight = 0;
    }
    else{
        leftHeight = left->height;
    }
    if(right == NULL){
        rightHeight = 0;
    }
    else{
        rightHeight = right->height;
    }
    return leftHeight - rightHeight;
}

struct Tree* balanceTree(struct Tree* t){
    if(t == NULL){
        return NULL;
    }
    t->left = balanceTree(t->left);
    t->right = balanceTree(t->right);
    int heightDiff = heightDifference(t->left, t->right);
    if(heightDiff > 1){
        if(leftHigherThanRight(t->left->left, t->left->right)){
            t = rotateRight(t);
        }
        else{
            t->left = rotateLeft(t->left);
            t = rotateRight(t);
        }
    }
    else if(heightDiff < -1){
        if(!leftHigherThanRight(t->right->left, t->right->right)){
            t = rotateLeft(t);
        }
        else{
            t->right = rotateRight(t->right);
            t = rotateLeft(t);
        }
    }
    return t;
}

void destroyTree(struct Tree* t){
    if(t == NULL){
        return;
    }
    destroyTree(t->left);
    destroyTree(t->right);
    free(t);
}

void printInOrder(struct Tree* t){
    if(t == NULL){
        return;
    }
    printInOrder(t->left);
    printf("%d \n", t->data);
    printInOrder(t->right);
}

struct Tree* createTree(){
    struct Tree* t = NULL;
    t = addToTree(t, -5);
    addToTree(t, 0);
    addToTree(t, 9);
    addToTree(t, 30);
    addToTree(t, 50);
    addToTree(t, 100);
    addToTree(t, 4);
    addToTree(t, 33);
    addToTree(t, 1);
    addToTree(t, 16);
    
    return t;
}



int main(){
    struct Tree* t = createTree();
    depth(t);
    t = balanceTree(t);
    if(abs(depth(t->left) - depth(t->right)) <= 1){
        printf("Balanced\n");
    }
}