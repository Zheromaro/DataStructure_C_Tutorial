#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include "MainStruct.h"


LinkedList *NewList();
LLNode *NewLLNode(int value);
void LLAdd(LinkedList *list, int value);
void LLAddNode(LinkedList *list, LLNode *newNode);
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode);
void LLAddAfter (LinkedList *list, LLNode *node, LLNode *newNode);
void LLRemove(LinkedList *list, int value);
void LLRemoveNode(LinkedList *list, LLNode *node);
void LLRemoveAll(LinkedList *list);
void LLPrint(LinkedList *list);
bool LLHasNode(LinkedList *list, LLNode *node);
LLNode *LLFindNode(LinkedList *list, int value);

#endif 