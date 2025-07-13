#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <stdbool.h>
#include "MainStruct.h"


DLinkedList *NewDList();
DLLNode *NewDLLNode(int value);
void DLLAdd(DLinkedList *list, int value);
void DLLAddNode(DLinkedList *list, DLLNode *newNode);
void DLLAddBefore (DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLAddAfter(DLinkedList *list, DLLNode *node, DLLNode *newNode);
void DLLRemove(DLinkedList *list, int value);
void DLLRemoveNode(DLinkedList *list, DLLNode *node);
void DLLRemoveAll(DLinkedList *list);
void DLLPrint(DLinkedList *list);
bool DLLHasNode(DLinkedList *list, DLLNode *node);
DLLNode *DLLFindNode(DLinkedList *list, int value);

// TODO: Add other 3 Tests
#endif 