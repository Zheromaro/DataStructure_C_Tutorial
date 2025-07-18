#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "LinkedList.h"


LinkedList *NewList()
{
    LinkedList *list = malloc(sizeof(LinkedList));
    if (list == NULL) exit(EXIT_FAILURE);
    list->size = 0;
    list->first = NULL;
    
    return list;
}
LLNode *NewLLNode(int value)
{
    LLNode *new = malloc(sizeof(LLNode));
    if (new == NULL) exit(EXIT_FAILURE);
    new->number = value;
    new->next = NULL;
    return new;
}
void LLAdd(LinkedList *list, int value)
{
    LLNode *newNode = NewLLNode(value);
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    newNode->next = list->first;
    list->first = newNode;
}
void LLAddNode(LinkedList *list, LLNode *newNode)
{
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    newNode->next = list->first;
    list->first = newNode;
}
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode)
{
    if (list == NULL || list->first == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    newNode->next = node;

    if(node == list->first){
        list->first = newNode;
        return;
    }

    LLNode *preElement = list->first;
    while (preElement->next != node)
    {   
        preElement = preElement->next;
    }
    preElement->next = newNode;
}
void LLAddAfter (LinkedList *list, LLNode *node, LLNode *newNode)
{
    if (list == NULL || list->first == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    newNode->next = node->next;
    node->next = newNode;
}
void LLRemove(LinkedList *list, int value)
{ 
    if (list == NULL || list->first == NULL) exit(EXIT_FAILURE);
    list->size--;

    LLNode *node = NULL;
    if(list->first->number == value) {
        node = list->first;
        list->first = list->first->next;
    }
    else
    {
        LLNode *preElement = list->first;
        while (preElement->next->number != value)
        {   
            preElement = preElement->next;
        }
        node = preElement->next;
        preElement->next = preElement->next->next;
    }
    
    free(node);
}
void LLRemoveNode(LinkedList *list, LLNode *node)
{ 
    if (list == NULL || list->first == NULL || node == NULL) exit(EXIT_FAILURE);
    list->size--;

    if(list->first == node) {
        list->first = list->first->next;
    }
    else
    {
        LLNode *preElement = list->first;
        while (preElement->next != node)
        {   
            preElement = preElement->next;
        }
        preElement->next = preElement->next->next;
    }
    
    free(node);
}
void LLRemoveAll(LinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);

    LLNode *current = list->first;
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
    
    LLNode *current = list->first;
    while (current != NULL)
    {
        printf("%d -> ", current->number);
        current = current->next;
    }
    printf("NULL\n");
}
bool LLHasNode(LinkedList *list, LLNode *node)
{
    if (list == NULL || node == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->first;
    while (current != NULL)
    {
        if(current == node) return true;
        current = current->next;
    }
    return false;
}
LLNode *LLFindNode(LinkedList *list, int value)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->first;
    while (current != NULL)
    {
        if(current->number == value) return current;
        current = current->next;
    }
    return NULL;
}
