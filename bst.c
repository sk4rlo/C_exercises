#include <stdlib.h>
#include <stdio.h>

//in a binary search tree, every node is a value cell and two arrows (left and right path)
struct node {
    int value;
    struct node *right, *left;
};

//add node deals with double pointers, *root is the pointer to struct while **root points to that pointer
void add_node(int val, struct node **root){
    //check if the tree has already a root value 
    if(*root==NULL){
        *root = malloc(sizeof(struct node));
        if (*root==NULL){
            printf("error in memory allocation");
            return;
        }
        (*root)->value = val;
        //root has null pointers to left and right nodes
        (*root)->left = NULL;
        (*root)->right = NULL;
        //case in which init is not null
    } else {
        /*check if the node to add is on the left or right path 
        this should be done recursively from the first node to which the new value will be inserted */

        //value is greather than root (right path)
        if(val > (*root)->value){
            //I give the address of the node on the right path to check it
            add_node(val, &(*root)->right);
        //value is smaller than root (left path)
        } else if(val < (*root)->value){
            add_node(val, &(*root)->left);
        } 
    }
}

//print tree strating from root node
void print_tree(struct node *root){
    if (root == NULL){
        return;
    }   
    //go there where there is a tree right   
    print_tree(root->left);
    //print current value
    printf("%d\n", root->value);
    //inspect right node path
    print_tree(root->right);
    //recursive calls are paused copies of the same function, not child processes
}

void free_tree(struct node *root){
    if (root == NULL){
        return;
    }   
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void){
    //where am I starting to develop the tree?
    struct node *tree_ptr = NULL;
    printf("tree points to %p\n", tree_ptr);
    //I pass the memory address so I do not need to return in the function
    add_node(8, &tree_ptr);
    printf("now tree points to value %d at address %p\n", tree_ptr->value, tree_ptr);
    add_node(3, &tree_ptr);
    add_node(10, &tree_ptr);
    add_node(1, &tree_ptr);
    //double values should be safely ignored
    add_node(10, &tree_ptr);
    add_node(6, &tree_ptr);
    //I pass tree_ptr, which points to the root node struct
    print_tree(tree_ptr);
    //release memory
    free_tree(tree_ptr);
    tree_ptr = NULL;
} 