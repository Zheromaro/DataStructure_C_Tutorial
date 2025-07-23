#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <stdbool.h>

typedef void(*Callback)(void *);
typedef bool(*CallbackCompare)(void *a, void *b);

typedef struct DLLNode DLLNode;
typedef struct DLinkedList DLinkedList;

DLinkedList *NewDLL(int dataSize, Callback free_callback, Callback print_callback, CallbackCompare compare_callback);
void FreeDLL(DLinkedList **list);
DLLNode *NewDLLNode(DLinkedList *list, void *data); 
void DLLAdd(DLinkedList *list, void *data);
void DLLAddNode(DLinkedList *list, DLLNode *newNode);
void DLLAddBefore (DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLAddAfter(DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLRemove(DLinkedList *list, void *data);
void DLLRemoveNode(DLinkedList *list, DLLNode *node);
void DLLRemoveAll(DLinkedList *list);
void DLLPrint(DLinkedList *list);
bool DLLHas(DLinkedList *list, void *data);
bool DLLHasNode(DLinkedList *list, DLLNode *node);
DLLNode *DLLFindNode(DLinkedList *list, void *data);
int DLLGetSize(DLinkedList *list);

#endif 