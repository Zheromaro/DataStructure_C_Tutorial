#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "DoubleLinkedList.h"
#include "sharedStruct/DLLStructImp.h"


void FreeDLLNodeData(CallbackFree freeCallback, void *data);
void PrintDLLNodeData(CallbackPrint printCallback, void *data);
bool CompareDLLNodeData(CallbackCompare compareCallback, void *data1, void *data2);


DLinkedList *NewDLL(int dataSize, CallbackObj_LL callObj)
{
    assert(dataSize > 0);	
    DLinkedList *list = malloc(sizeof(DLinkedList));
    if (list == NULL) exit(EXIT_FAILURE);

    list->length = 0;
	list->head = NULL;
	list->tail = NULL;
	list->data_size = dataSize;
	list->callObj.callbackFree = callObj.callbackFree;
	list->callObj.callbackPrint = callObj.callbackPrint;
	list->callObj.callbackCompare =  callObj.callbackCompare;
    
    return list;
}
void FreeDLL(DLinkedList **list){
	assert(list != NULL);
	assert(*list != NULL);
    
	DLLRemoveAll(*list);
	free(*list);
    *list = NULL;
}
DLLNode *NewDLLNode(DLinkedList *list, void *data)
{
    assert(list != NULL);
	assert(data != NULL);

    DLLNode *result = calloc(sizeof(DLLNode), 1);
	if (result == NULL) exit(EXIT_FAILURE);
	result->data = malloc(list->data_size);
	if (result->data == NULL) exit(EXIT_FAILURE);
    
    if(list->callObj.callbackCompare != NULL)
        memcpy(result->data, data, list->data_size);
    else // if we are Comparing by address store address
        result->data = data;
    result->next = NULL;
    result->previous = NULL;

    return result;
}
void DLLAdd(DLinkedList *list, void *data)
{
    assert(list != NULL);
	assert(data != NULL);

    DLLNode *newNode = NewDLLNode(list, data);
    if (newNode == NULL) exit(EXIT_FAILURE);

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
    assert(list != NULL);
	assert(newNode != NULL);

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
    assert(list != NULL);
	assert(node != NULL);
	assert(newNode != NULL);
    
    if (list->head == NULL) return;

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
    assert(list != NULL);
	assert(node != NULL);
	assert(newNode != NULL);

    if (list->head == NULL) return;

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
    assert(list != NULL);
	assert(data != NULL);

    if (list->head == NULL) return;

    list->length--;

    // Removing
    DLLNode *node = NULL;
    if (CompareDLLNodeData(list->callObj.callbackCompare, list->tail->data, data) == true && 
        CompareDLLNodeData(list->callObj.callbackCompare, list->head->data, data) == true)
    {
        node = list->head;
        list->head = NULL;
        list->tail = NULL;
    }
    else if (CompareDLLNodeData(list->callObj.callbackCompare, list->head->data, data) == true) {
        node = list->head;
        if (list->head->next != NULL) 
            list->head->next->previous = NULL;
        list->head = list->head->next;
    }
    else if (CompareDLLNodeData(list->callObj.callbackCompare, list->tail->data, data) == true)
    {
        node = list->tail;
        if (list->tail->previous != NULL) 
            list->tail->previous->next = NULL;
        list->tail = list->tail->previous;
    }
    else
    {
        DLLNode *currentNode = list->head;
        while (CompareDLLNodeData(list->callObj.callbackCompare, currentNode->data, data) == false)
        {   
            currentNode = currentNode->next;
        }
        node = currentNode;
        currentNode->previous->next = currentNode->next;
        currentNode->next->previous = currentNode->previous;
    }
    
    if (node != NULL)
    {
        FreeDLLNodeData(list->callObj.callbackFree, node->data);
        free(node);
    }
}
void DLLRemoveNode(DLinkedList *list, DLLNode *node)
{
    assert(list != NULL);
	assert(node != NULL);

    if (list->head == NULL) return;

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
        FreeDLLNodeData(list->callObj.callbackFree, node->data);
        free(node);
    }
}
void DLLRemoveAll(DLinkedList *list)
{
    assert(list != NULL);
    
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
    assert(list != NULL);
    
    DLLNode *current = list->head;

    printf("NULL <- ");
    while (current != NULL)
    {
        printf("(");
        PrintDLLNodeData(list->callObj.callbackPrint, current->data);
        printf(")");
        if (current->next != NULL) printf(" <-> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}
bool DLLHas(DLinkedList *list, void *data)
{
    assert(list != NULL);
	assert(data != NULL);
    
    DLLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareDLLNodeData(list->callObj.callbackCompare, current->data, data) == true) return true;
        current = current->next;
    }
    return false;
}
bool DLLHasNode(DLinkedList *list, DLLNode *node)
{
    assert(list != NULL);
	assert(node != NULL);
    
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
    assert(list != NULL);
	assert(data != NULL);
    
    DLLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareDLLNodeData(list->callObj.callbackCompare, current->data, data) == true) return current;
        current = current->next;
    }
    return NULL;
}
int DLLGetSize(DLinkedList *list)
{
    assert(list != NULL);
    
    return list->length;
}

// private
void FreeDLLNodeData(CallbackFree freeCallback, void *data) {
	if (freeCallback != NULL)
		freeCallback(data);
}
void PrintDLLNodeData(CallbackPrint printCallback, void *data)
{
    if (printCallback != NULL)
		printCallback(data);
    else
        printf("%p", data);
}
bool CompareDLLNodeData(CallbackCompare compareCallback, void *data1, void *data2)
{
    if (compareCallback != NULL)
    {
		return compareCallback(data1, data2);
    }
    else 
    {
        return data1 == data2;
    }
}