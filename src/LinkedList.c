#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "LinkedList.h"


typedef struct LLNode
{
    void *data;
    LLNode *next;
} LLNode;
typedef struct LinkedList
{
    LLNode *head;
    int length;
	int data_size;
	Callback callbackFree;
	Callback callbackPrint;
	CallbackCompare callbackCompare;
} LinkedList;

void FreeLLNodeData(Callback freeCallback, void *data);
void PrintLLNodeData(Callback printCallback, void *data);
bool CompareLLNodeData(CallbackCompare compareCallback, void *data1, void *data2);


LinkedList *NewLL(int dataSize, 
                    Callback free_callback, 
                    Callback print_callback, 
                    CallbackCompare compare_callback)
{
    assert(dataSize > 0);	
	LinkedList *list = malloc(sizeof(LinkedList));
    if (list == NULL) exit(EXIT_FAILURE);

	list->length = 0;
	list->head = NULL;
	list->data_size = dataSize;
	list->callbackFree = free_callback;
	list->callbackPrint = print_callback;
	list->callbackCompare = compare_callback;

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
    LLNode *result = calloc(sizeof(LLNode), 1);
	assert(result != NULL);
	result->data = malloc(list->data_size);
	assert(result->data != NULL);

	result->data = data;
    result->next = NULL;

    return result;
}
void LLAdd(LinkedList *list, void *data)
{
    LLNode *newNode = NewLLNode(list, data);
	assert(newNode != NULL);
    assert(list != NULL);
	assert(data != NULL);

    list->length++;

    // Inserting the element 
    newNode->next = list->head;
    list->head = newNode;
}
void LLAddNode(LinkedList *list, LLNode *newNode)
{
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element 
    newNode->next = list->head;
    list->head = newNode;
}
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode)
{
    if (list == NULL || list->head == NULL || newNode == NULL) exit(EXIT_FAILURE);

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
    if (list == NULL || list->head == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->length++;

    // Inserting the element 
    newNode->next = node->next;
    node->next = newNode;
}
void LLRemove(LinkedList *list, void *data)
{ 
    assert(list != NULL);
    assert(list->head != NULL);
    list->length--;

    LLNode *node = NULL;
    if(list->head->data == data) {
        node = list->head;
        list->head = list->head->next;
    }
    else
    {
        LLNode *preElement = list->head;
        while (preElement->next != NULL && preElement->next->data != data)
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
        FreeLLNodeData(list->callbackFree, node->data);
        free(node);
    }
}
void LLRemoveNode(LinkedList *list, LLNode *node)
{ 
    if (list == NULL || list->head == NULL || node == NULL) exit(EXIT_FAILURE);
    list->length--;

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
        FreeLLNodeData(list->callbackFree, node->data);
        free(node);
    }
}
void LLRemoveAll(LinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);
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
    if (list == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        printf("(");
        PrintLLNodeData(list->callbackPrint, current->data);
        printf(") ->");
        current = current->next;
    }
    printf("NULL\n");
}
bool LLHas(LinkedList *list, void *data)
{
    if (list == NULL || data == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        if(CompareLLNodeData(list->callbackCompare, current->data, data) == true) return true;
        current = current->next;
    }
    return false;
}
bool LLHasNode(LinkedList *list, LLNode *node)
{
    if (list == NULL || node == NULL) exit(EXIT_FAILURE);
    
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
    if (list == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->head;
    while (current != NULL)
    {
        if(current->data == data) return current;
        current = current->next;
    }
    return NULL;
}
int LLGetSize(LinkedList *list)
{
    return list->length;
}

// private
void FreeLLNodeData(Callback freeCallback, void *data) {
	if (freeCallback != NULL)
		freeCallback(data);
}
void PrintLLNodeData(Callback printCallback, void *data)
{
    if (printCallback != NULL)
		printCallback(data);
    else
        printf("%p", data);
}
bool CompareLLNodeData(CallbackCompare compareCallback, void *data1, void *data2)
{
    if (compareCallback != NULL)
		return compareCallback(data1, data2);
    else {
        return data1 == data2;
    }
}