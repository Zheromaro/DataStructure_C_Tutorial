#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "AVLTree.h"
#include "Healper.h"

struct AVLTreeNode
{
    int value;
    AVLTreeNode *left;
    AVLTreeNode *right;
    int height;
};

AVLTreeNode *GetMinAVLNode(AVLTreeNode *root);
AVLTreeNode *NewAVLNode(int value);
int AVLHeight(AVLTreeNode *node);
int AVLGetBalance(AVLTreeNode *node); 
AVLTreeNode *LeftRotate(AVLTreeNode *x);
AVLTreeNode *RightRotate(AVLTreeNode *x);
void AVLTreePrintRec(AVLTreeNode *root, int level);


AVLTreeNode *AVLTreeInsert(AVLTreeNode *root, int value)
{
    // 1. Perform standard BST insertion
    if (root == NULL)
        return NewAVLNode(value);

    if (value < root->value)
        root->left = AVLTreeInsert(root->left, value);
    else if (value > root->value)
        root->right = AVLTreeInsert(root->right, value);
    else // Equal keys are not allowed in BST
        return root;
    

    // 2. Balancing
    root->height = 1 + Max(AVLHeight(root->left), AVLHeight(root->right));
    int balance = AVLGetBalance(root);

    // LL
    if (balance > 1 && value < root->left->value)
        return RightRotate(root);

    // RR
    if (balance < -1 && value > root->right->value)
        return LeftRotate(root);

    // LR
    if (balance > 1 && value > root->left->value) {
        root->left = LeftRotate(root->left);
        return RightRotate(root);
    }

    // RL
    if (balance < -1 && value < root->right->value) {
        root->right = RightRotate(root->right);
        return LeftRotate(root);
    }

    return root;
}
AVLTreeNode *AVLTreeDelete(AVLTreeNode *root, int value)
{
    // 1. Perform standard BST deletion
    if (root == NULL)
        return root; // not found
    if (value < root->value)
        root->left = AVLTreeDelete(root->left, value);
    else if (value > root->value)
        root->right = AVLTreeDelete(root->right, value);
    else
    {
        if (root->left == NULL || root->right == NULL)
        {
            AVLTreeNode *temp = (root->left) ? root->left : root->right;
            if (temp == NULL)
            {
                temp = root;
                root = NULL;
            }
            else
                *root = *temp;

            free(temp);
        }
        else
        {
            AVLTreeNode *temp = GetMinAVLNode(root->right);
            root->value = temp->value;
            root->right =  AVLTreeDelete(root->right, temp->value);
        }
    }

    // 2. Balancing
    if (root == NULL) return root;

    root->height = 1 + Max(AVLHeight(root->left), AVLHeight(root->right));
    int balance = AVLGetBalance(root);

    // R0, R1
    if (balance > 1 && AVLGetBalance(root->left) >= 0)
        return RightRotate(root);

    // R(-1)
    if (balance > 1 && AVLGetBalance(root->left) < 0)
    {
        root->left =  LeftRotate(root->left);
        return RightRotate(root);
    }

    // L(-1), L0
    if (balance < -1 && AVLGetBalance(root->right) <= 0)
        return LeftRotate(root);

    // L1
    if (balance < -1 && AVLGetBalance(root->right) > 0)
    {
        root->right = RightRotate(root->right);
        return LeftRotate(root);
    }

    return root;
}
bool AVLTreeHasNode(AVLTreeNode *root, int value)
{
    if (root == NULL){ 
        return false;
    }
    if (root->value == value){ 
        return true;
    }
    if (value < root->value){
        return AVLTreeHasNode(root->left, value);
    } else {
        return AVLTreeHasNode(root->right, value);
    }
}
int AVLTreeDepth(AVLTreeNode *root)
{
    if (root == NULL)
        return 0;
    
    if (root->left != NULL && root->right != NULL)
        return 1 + Max(AVLTreeDepth(root->left), AVLTreeDepth(root->right));
    if (root->left != NULL)
        return 1 + AVLTreeDepth(root->left);
    if (root->right != NULL)
        return 1 + AVLTreeDepth(root->right);
    
    return 1;
}
void AVLTreePrint(AVLTreeNode *root)
{
    AVLTreePrintRec(root, 0);
    printf("--- done ---\n");
}

// private
AVLTreeNode *NewAVLNode(int value)
{
    AVLTreeNode *result = malloc(sizeof(AVLTreeNode));
    if (result == NULL) exit(EXIT_FAILURE);

    result->value = value;
    result->left = NULL;
    result->right = NULL;
    result->height = 1;
    return result;
}
AVLTreeNode *GetMinAVLNode(AVLTreeNode *root)
{
    AVLTreeNode *current = root;
    while (current->left != NULL)
        current = current->left;
    
    return current;
}
int AVLHeight(AVLTreeNode *node)
{
    if (node == NULL)
        return 0;
    
    return node->height;
}
int AVLGetBalance(AVLTreeNode *node)
{
    if (node == NULL)
        return 0;
    
    return AVLHeight(node->left) - AVLHeight(node->right);
}
AVLTreeNode *LeftRotate(AVLTreeNode *x)
{
    AVLTreeNode *y = x->right;
    AVLTreeNode *T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = Max(AVLHeight(x->left), AVLHeight(x->right)) + 1;
    y->height = Max(AVLHeight(y->left), AVLHeight(y->right)) + 1;
    return y;
}
AVLTreeNode *RightRotate(AVLTreeNode *y)
{
    AVLTreeNode *x = y->left;
    AVLTreeNode *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = Max(AVLHeight(y->left), AVLHeight(y->right)) + 1;
    x->height = Max(AVLHeight(x->left), AVLHeight(x->right)) + 1;
    return x;
}
void AVLTreePrintRec (AVLTreeNode *root, int level)
{
  int i;

  if ( root == NULL ) {
    Padding ( '\t', level );
    puts ( "~" );
  }
  else {
    AVLTreePrintRec ( root->right, level + 1 );
    Padding ( '\t', level );
    printf ( "%d\n", root->value );
    AVLTreePrintRec ( root->left, level + 1 );
  }
}
