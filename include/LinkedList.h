#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>



typedef void(*Callback)(void *);
typedef bool(*CallbackCompare)(void *a, void *b);

typedef struct LLNode LLNode;
typedef struct LinkedList LinkedList;

/*  creat new LinkedList 

    - dataSize :
     necessary put "sizeof(YourDataType)" for the LinkedList to Allocate the memory correctly
    - free_callback : 
    for complex struct not necessary for simple type
    - print_callback : 
    LLPrint Will print the address of node->data in console
    add "print_callback" if you want to print other values
    - compare_callback : 
    LLHas will look for node with the same data pointer 
    add "compare_callback" if you want to compare different things
*/
LinkedList *NewLL(int dataSize, Callback free_callback, Callback print_callback, CallbackCompare compare_callback);
void FreeLL(LinkedList **list);
LLNode *NewLLNode(LinkedList *list, void *data);
void LLAdd(LinkedList *list, void *data);
void LLAddNode(LinkedList *list, LLNode *newNode);
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode);
void LLAddAfter (LinkedList *list, LLNode *node, LLNode *newNode);
void LLRemove(LinkedList *list, void *data);
void LLRemoveNode(LinkedList *list, LLNode *node);
void LLRemoveAll(LinkedList *list);
void LLPrint(LinkedList *list);
bool LLHas(LinkedList *list, void *data);
bool LLHasNode(LinkedList *list, LLNode *node);
LLNode *LLFindNode(LinkedList *list, void *data);
int LLGetSize(LinkedList *list);

#endif 