#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "LinkedList.h"


LinkedList *NewList()
{
    LinkedList *list = malloc(sizeof(*list));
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
void LLAdd(LinkedList *list, LLNode *newNode)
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
void LLRemove(LinkedList *list, LLNode **pnode)
{ 
    LLNode *node = *pnode;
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
    *pnode = NULL;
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
        LLRemove(list, &preNode);
    }
    LLRemove(list, &current);
}
void PrintList(LinkedList *list)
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
bool FindLLNode(LinkedList *list, LLNode *node)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    LLNode *current = list->first;
    while (current != NULL)
    {
        if(current == node) return true;
        current = current->next;
    }
    return false;
}
