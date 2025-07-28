#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "BinaryTree.h"
#include "Healper.h"

struct BTreeNode
{
    int value;
    BTreeNode *left;
    BTreeNode *right;
};

BTreeNode *GetMinBNode(BTreeNode *root);
BTreeNode *NewBTreeRoot(int value);
void BTreePrintRec(BTreeNode *root, int level);


bool BSTreeAdd(BTreeNode **rootptr, int value)
{
    BTreeNode *root = *rootptr;
    if (root == NULL)
    {
        (*rootptr) = NewBTreeRoot(value);
        return true;
    }
    if (root->value == value)
    {
        return false;
    }
    if (value < root->value)
    {
        return BSTreeAdd(&(root->left), value);
    } else {
        return BSTreeAdd(&(root->right), value);
    }
}
bool BSTreeRemove(BTreeNode **rootptr, int value)
{
    BTreeNode *root = *rootptr;
    if (root == NULL)
        return false;
    if (value < root->value)
        return BSTreeRemove(&root->left, value);
    else if (value > root->value)
        return BSTreeRemove(&root->right, value);
    else
    {
        if (root->left == NULL || root->right == NULL)
        {
            BTreeNode *temp = (root->left) ? root->left : root->right;
            if (temp == NULL)
            {
                temp = root;
                (*rootptr) = NULL;
            }
            else
                *root = *temp;

            free(temp);
            
            return true;
        }
        else
        {
            BTreeNode *temp = GetMinBNode(root->right);
            root->value = temp->value;
            return BSTreeRemove(&root->right, temp->value);
        }
         
    }
}
bool BSTreeHas(BTreeNode *root, int value)
{
    if (root == NULL)
    {
        return false;
    }
    if (root->value == value)
    {
        return true;
    }
    
    if (value < root->value)
    {
        return BSTreeHas(root->left, value);
    } else {
        return BSTreeHas(root->right, value);
    }
    
}
int BSTreeDepth(BTreeNode *root)
{
    if (root == NULL)
        return 0;
    
    if (root->left != NULL && root->right != NULL)
        return 1 + Max(BSTreeDepth(root->left), BSTreeDepth(root->right));
    if (root->left != NULL)
        return 1 + BSTreeDepth(root->left);
    if (root->right != NULL)
        return 1 + BSTreeDepth(root->right);
    
    return 1;
}
void BSTreePrint(BTreeNode *root)
{
    BTreePrintRec(root, 0);
    printf("--- done ---\n");
}

// private
BTreeNode *NewBTreeRoot(int value)
{
    BTreeNode *result = malloc(sizeof(BTreeNode));
    if (result == NULL) exit(EXIT_FAILURE);

    result->value = value;
    result->left = NULL;
    result->right = NULL;
    
    return result;
}
BTreeNode *GetMinBNode(BTreeNode *root)
{
    BTreeNode *current = root;
    while (current->left != NULL)
        current = current->left;
    
    return current;
}
void BTreePrintRec ( BTreeNode *root, int level )
{
  int i;

  if ( root == NULL ) {
    Padding ( '\t', level );
    puts ( "~" );
  }
  else {
    BTreePrintRec ( root->right, level + 1 );
    Padding ( '\t', level );
    printf ( "%d\n", root->value );
    BTreePrintRec ( root->left, level + 1 );
  }
}