#ifndef BINARY_TREE
#define BINARY_TREE


typedef struct BTreeNode BTreeNode;

bool BTreeInsert(BTreeNode **rootptr, int value);
bool BTreeDelete(BTreeNode **rootptr, int value);
bool BTreeHasNode(BTreeNode *root, int value);
int  BTreeDepth(BTreeNode *root);
void BTreePrint(BTreeNode *root);

#endif