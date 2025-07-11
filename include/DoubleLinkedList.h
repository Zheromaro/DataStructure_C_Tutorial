#include <stdbool.h>

typedef struct DLLNode DLLNode;
struct DLLNode
{
    int number;
    DLLNode *next;
    DLLNode *previous;
};
typedef struct DLinkedList DLinkedList;
struct DLinkedList
{
    DLLNode *first;
    DLLNode *last;
    int size;
};

DLinkedList *NewDList();
DLLNode *NewDLLNode(int value);
void DLLAdd(DLinkedList *list, DLLNode *newNode);
void DLLAddBefore (DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLAddAfter(DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLRemove(DLinkedList *list, DLLNode **node);
void DLLRemoveAll(DLinkedList *list);
void PrintDList(DLinkedList *list);
bool FindDLLNode(DLinkedList *list, DLLNode *node);