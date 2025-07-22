#ifndef AVL_TREE_H
#define AVL_TREE_H


typedef struct AVLTreeNode AVLTreeNode;

AVLTreeNode *AVLTreeInsert(AVLTreeNode *root, int value);
AVLTreeNode *AVLTreeDelete(AVLTreeNode *root, int value);
bool AVLTreeHasNode(AVLTreeNode *root, int value);
int  AVLTreeDepth(AVLTreeNode *root);
void AVLTreePrint(AVLTreeNode *root);

#endif