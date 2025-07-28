#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"


void FreeLLNodeData(CallbackFree freeCallback, void *data);
void PrintLLNodeData(CallbackPrint printCallback, void *data);
bool CompareLLNodeData(CallbackCompare compareCallback, void *data1, void *data2);


LinkedList *NewLL(int dataSize, CallbackObj_LL callObj)
{
    assert(dataSize > 0);	
	LinkedList *list = malloc(sizeof(LinkedList));
    if (list == NULL) exit(EXIT_FAILURE);

	list->length = 0;
	list->head = NULL;
	list->data_size = dataSize;
	list->callObj.callbackFree = callObj.callbackFree;
	list->callObj.callbackPrint = callObj.callbackPrint;
	list->callObj.callbackCompare = callObj.callbackCompare;

	return list;
}
void FreeLL(LinkedList **list){
	assert(*list != NULL);
    
	LLRemoveAll(*list);
	free(*list);
    *list = NULL;
}
LLNode *NewLLNode(LinkedList *list, void *data)
{
	assert(list != NULL);
	assert(data != NULL);

    LLNode *result = calloc(sizeof(LLNode), 1);
	if (result == NULL) exit(EXIT_FAILURE);
	result->data = malloc(list->data_size);
	if (result->data == NULL) exit(EXIT_FAILURE);

	if(list->callObj.callbackCompare != NULL)
        memcpy(result->data, data, list->data_size);
    else // if we are Comparing by address store address
        result->data = data;
    result->next = NULL;

    return result;
}
void LLAdd(LinkedList *list, void *data)
{
	assert(list != NULL);
	assert(data != NULL);

    LLNode *newNode = NewLLNode(list, data);
	if (newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element 
    newNode->next = list->head;
    list->head = newNode;
}
void LLAddNode(LinkedList *list, LLNode *newNode)
{
	assert(list != NULL);
	assert(newNode != NULL);

    list->length++;

    // Inserting the element 
    newNode->next = list->head;
    list->head = newNode;
}
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode)
{
	assert(list != NULL); 
	assert(newNode != NULL);
	assert(node != NULL);

    list->length++;

    // Inserting the element 
    newNode->next = node;

    if(node == list->head){
        list->head = newNode;
        return;
    }

    LLNode *preElement = list->head;
    while (preElement->next != node)
    {   
        preElement = preElement->next;
    }
    preElement->next = newNode;
}
void LLAddAfter (LinkedList *list, LLNode *node, LLNode *newNode)
{
	assert(list != NULL); 
	assert(newNode != NULL);
	assert(node != NULL);

    list->length++;

    // Inserting the element 
    newNode->next = node->next;
    node->next = newNode;
}
void LLRemove(LinkedList *list, void *data)
{ 
    assert(list != NULL);
    assert(data != NULL);
    
    list->length--;
    
    if (list->head == NULL) return;
    LLNode *node = NULL;
    
    if(CompareLLNodeData(list->callObj.callbackCompare, list->head->data, data) == true) {
        node = list->head;
        list->head = list->head->next;
    }
    else
    {
        LLNode *preElement = list->head;
        while (preElement->next != NULL && 
               CompareLLNodeData(list->callObj.callbackCompare, preElement->next->data, data) == false)
        {   
            preElement = preElement->next;
        }
        if (preElement->next != NULL)
        {
            node = preElement->next;
            preElement->next = preElement->next->next;
        }

    }

    if (node != NULL)
    {
        FreeLLNodeData(list->callObj.callbackFree, node->data);
        free(node);
    }
}
void LLRemoveNode(LinkedList *list, LLNode *node)
{ 
    assert(list != NULL);
    assert(node != NULL);

    list->length--;
    
    if (list->head == NULL) return;
    if(list->head == node) {
        list->head = list->head->next;
    }
    else
    {
        LLNode *preElement = list->head;
        while (preElement->next != node && preElement->next != NULL)
        {   
            preElement = preElement->next;
        }
        if (preElement->next != NULL)
            preElement->next = preElement->next->next;
    }
    
    if (node != NULL)
    {
        FreeLLNodeData(list->callObj.callbackFree, node->data);
        free(node);
    }
}
void LLRemoveAll(LinkedList *list)
{
    assert(list != NULL);
    
    if (list->head == NULL) return;
    LLNode *current = list->head;
    LLNode *preNode = NULL;
    while (current->next != NULL)
    {
        preNode = current;
        current = current->next;
        LLRemoveNode(list, preNode);
    }
    LLRemoveNode(list, current);
}
void LLPrint(LinkedList *list)
{
    assert(list != NULL);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        printf("(");
        PrintLLNodeData(list->callObj.callbackPrint, current->data);
        printf(") ->");
        current = current->next;
    }
    printf("NULL\n");
}
bool LLHas(LinkedList *list, void *data)
{
    assert(list != NULL);
    assert(data != NULL);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareLLNodeData(list->callObj.callbackCompare, current->data, data) == true) return true;
        current = current->next;
    }
    return false;
}
bool LLHasNode(LinkedList *list, LLNode *node)
{
    assert(list != NULL);
    assert(node != NULL);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        if(current == node) return true;
        current = current->next;
    }
    return false;
}
LLNode *LLFindNode(LinkedList *list, void *data)
{
    assert(list != NULL);
    assert(data != NULL);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareLLNodeData(list->callObj.callbackCompare, current->data, data) == true) 
            return current;
        current = current->next;
    }

    return NULL;
}
int LLGetSize(LinkedList *list)
{
    assert(list != NULL);
    return list->length;
}

// private
void FreeLLNodeData(CallbackFree freeCallback, void *data) {
	if (freeCallback != NULL)
		freeCallback(data);
}
void PrintLLNodeData(CallbackPrint printCallback, void *data)
{
    if (printCallback != NULL)
    {
		printCallback(data);
    }
    else
    {
        printf("%p", data);
    }
}
bool CompareLLNodeData(CallbackCompare compareCallback, void *data1, void *data2)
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