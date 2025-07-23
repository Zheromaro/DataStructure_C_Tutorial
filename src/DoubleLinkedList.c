#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include "DoubleLinkedList.h"


typedef struct DLLNode
{
    void *data;
    DLLNode *next;
    DLLNode *previous;
} DLLNode;
typedef struct DLinkedList
{
    DLLNode *head;
    DLLNode *tail;
    int length;
	int data_size;
	Callback callbackFree;
	Callback callbackPrint;
	CallbackCompare callbackCompare;
} DLinkedList;

void FreeDLLNodeData(Callback freeCallback, void *data);
void PrintDLLNodeData(Callback printCallback, void *data);
bool CompareDLLNodeData(CallbackCompare compareCallback, void *data1, void *data2);


DLinkedList *NewDLL(int dataSize, 
                    Callback free_callback, 
                    Callback print_callback, 
                    CallbackCompare compare_callback)
{
    assert(dataSize > 0);	
    DLinkedList *list = malloc(sizeof(DLinkedList));
    if (list == NULL) exit(EXIT_FAILURE);

    list->length = 0;
	list->head = NULL;
	list->tail = NULL;
	list->data_size = dataSize;
	list->callbackFree = free_callback;
	list->callbackPrint = print_callback;
	list->callbackCompare = compare_callback;
    
    return list;
}
void FreeDLL(DLinkedList **list){
	assert(*list != NULL);
    
	DLLRemoveAll(*list);
	free(*list);
    *list = NULL;
}
DLLNode *NewDLLNode(DLinkedList *list, void *data)
{
    DLLNode *result = calloc(sizeof(DLLNode), 1);
	assert(result != NULL);
	result->data = malloc(list->data_size);
	assert(result->data != NULL);
    
    result->data = data;
    result->next = NULL;
    result->previous = NULL;

    return result;
}
void DLLAdd(DLinkedList *list, void *data)
{
    DLLNode *newNode = NewDLLNode(list, data);
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element
    if (list->head != NULL) list->head->previous = newNode;
    newNode->next = list->head;
    // set first & last
    list->head = newNode;
    if (list->length == 1) list->tail = newNode;
}
void DLLAddNode(DLinkedList *list, DLLNode *newNode)
{
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element
    if (list->head != NULL) list->head->previous = newNode;
    newNode->next = list->head;
    // set first & last
    list->head = newNode;
    if (list->length == 1) list->tail = newNode;
}
void DLLAddBefore (DLinkedList *list, DLLNode *node, DLLNode *newNode)
{
    if (list == NULL || list->head == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element 
    newNode->next = node;
    newNode->previous = node->previous;
    if(node->previous != NULL) node->previous->next = newNode;
    node->previous = newNode;
    
    if(node == list->head) list->head = newNode;
}
void DLLAddAfter(DLinkedList *list, DLLNode *node, DLLNode *newNode)
{
    if (list == NULL || list->head == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element 
    if (node == list->tail) list->tail = newNode;

    newNode->next = node->next;
    newNode->previous = node;
    if (node->next != NULL) node->next->previous = newNode;
    node->next = newNode;
}
void DLLRemove(DLinkedList *list, void *data)
{
    if (list == NULL || list->head == NULL) exit(EXIT_FAILURE);
    list->length--;

    // Removing
    DLLNode *node = NULL;
    if (data == list->tail->data && data == list->head->data)
    {
        node = list->head;
        list->head = NULL;
        list->tail = NULL;
    }
    else if (data == list->head->data) {
        node = list->head;
        if (list->head->next != NULL) 
            list->head->next->previous = NULL;
        list->head = list->head->next;
    }
    else if (data == list->tail->data)
    {
        node = list->tail;
        if (list->tail->previous != NULL) 
            list->tail->previous->next = NULL;
        list->tail = list->tail->previous;
    }
    else
    {
        DLLNode *currentNode = list->head;
        while (currentNode->data != data)
        {   
            currentNode = currentNode->next;
        }
        node = currentNode;
        currentNode->previous->next = currentNode->next;
        currentNode->next->previous = currentNode->previous;
    }
    
    if (node != NULL)
    {
        FreeDLLNodeData(list->callbackFree, node->data);
        free(node);
    }
}
void DLLRemoveNode(DLinkedList *list, DLLNode *node)
{
    if (list == NULL || list->head == NULL || node == NULL) exit(EXIT_FAILURE);
    list->length--;

    // Removing
    if (node == list->tail && node == list->head)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else if (node == list->head) {
        if (node->next != NULL) 
            node->next->previous = NULL;
        list->head = node->next;
    }
    else if (node == list->tail)
    {
        if (node->previous != NULL) 
            node->previous->next = NULL;
        list->tail = node->previous;
    }
    else
    {
        node->previous->next = node->next;
        node->next->previous = node->previous;
    }
    
    if (node != NULL)
    {
        FreeDLLNodeData(list->callbackFree, node->data);
        free(node);
    }
}
void DLLRemoveAll(DLinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);
    if (list->head == NULL) return;

    DLLNode *current = list->head;
    while (current->next != NULL)
    {
        current = current->next;
        DLLRemoveNode(list, current->previous);
    }
    DLLRemoveNode(list, current);
}
void DLLPrint(DLinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->head;

    printf("NULL <- ");
    while (current != NULL)
    {
        printf("(");
        PrintDLLNodeData(list->callbackPrint, current->data);
        printf(")");
        if (current->next != NULL) printf(" <-> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}
bool DLLHas(DLinkedList *list, void *data)
{
    if (list == NULL || data == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareDLLNodeData(list->callbackCompare, current->data, data) == true) return true;
        current = current->next;
    }
    return false;
}
bool DLLHasNode(DLinkedList *list, DLLNode *node)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->head;
    while (current != NULL)
    {
        if(current == node) return true;
        current = current->next;
    }
    return false;
}
DLLNode *DLLFindNode(DLinkedList *list, void *data)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->head;
    while (current != NULL)
    {
        if(current->data == data) return current;
        current = current->next;
    }
    return NULL;
}
int DLLGetSize(DLinkedList *list)
{
    return list->length;
}

// private
void FreeDLLNodeData(Callback freeCallback, void *data) {
	if (freeCallback != NULL)
		freeCallback(data);
}
void PrintDLLNodeData(Callback printCallback, void *data)
{
    if (printCallback != NULL)
		printCallback(data);
    else
        printf("%p", data);
}
bool CompareDLLNodeData(CallbackCompare compareCallback, void *data1, void *data2)
{
    if (compareCallback != NULL)
		return compareCallback(data1, data2);
    else {
        return data1 == data2;
    }
}