#ifndef BINARY_TREE_H
#define BINARY_TREE_H


typedef struct BTreeNode BTreeNode;

bool BTreeInsert(BTreeNode **rootptr, int value);
bool BTreeDelete(BTreeNode **rootptr, int value);
bool BTreeHasNode(BTreeNode *root, int value);
int  BTreeDepth(BTreeNode *root);
void BTreePrint(BTreeNode *root);

#endif