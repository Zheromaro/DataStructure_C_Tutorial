#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "DoubleLinkedList.h"


DLinkedList *NewDList()
{
    DLinkedList *list = malloc(sizeof(*list));
    if (list == NULL) exit(EXIT_FAILURE);
    list->size = 0;
    list->first = NULL;
    
    return list;
}
DLLNode *NewDLLNode(int value)
{
    DLLNode *node = malloc(sizeof(DLLNode));
    if (node == NULL) exit(EXIT_FAILURE);
    node->number = value;
    node->next = NULL;
    node->previous = NULL;

    return node;
}
void DLLAdd(DLinkedList *list, int value)
{
    DLLNode *newNode = NewDLLNode(value);
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element
    if (list->first != NULL) list->first->previous = newNode;
    newNode->next = list->first;
    // set first & last
    list->first = newNode;
    if (list->size == 1) list->last = newNode;
}
void DLLAddNode(DLinkedList *list, DLLNode *newNode)
{
    if (list == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element
    if (list->first != NULL) list->first->previous = newNode;
    newNode->next = list->first;
    // set first & last
    list->first = newNode;
    if (list->size == 1) list->last = newNode;
}
void DLLAddBefore (DLinkedList *list, DLLNode *node, DLLNode *newNode)
{
    if (list == NULL || list->first == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    newNode->next = node;
    newNode->previous = node->previous;
    if(node->previous != NULL) node->previous->next = newNode;
    node->previous = newNode;
    
    if(node == list->first) list->first = newNode;
}
void DLLAddAfter(DLinkedList *list, DLLNode *node, DLLNode *newNode)
{
    if (list == NULL || list->first == NULL || newNode == NULL) exit(EXIT_FAILURE);

    list->size++;

    // Inserting the element 
    if (node == list->last) list->last = newNode;

    newNode->next = node->next;
    newNode->previous = node;
    if (node->next != NULL) node->next->previous = newNode;
    node->next = newNode;
}
void DLLRemove(DLinkedList *list, int value)
{
    if (list == NULL || list->first == NULL) exit(EXIT_FAILURE);
    list->size--;

    // Removing
    DLLNode *node = NULL;
    if (value == list->last->number && value == list->first->number)
    {
        node = list->first;
        list->first = NULL;
        list->last = NULL;
    }
    else if (value == list->first->number) {
        node = list->first;
        if (list->first->next != NULL) 
            list->first->next->previous = NULL;
        list->first = list->first->next;
    }
    else if (value == list->last->number)
    {
        node = list->last;
        if (list->last->previous != NULL) 
            list->last->previous->next = NULL;
        list->last = list->last->previous;
    }
    else
    {
        DLLNode *currentNode = list->first;
        while (currentNode->number != value)
        {   
            currentNode = currentNode->next;
        }
        node = currentNode;
        currentNode->previous->next = currentNode->next;
        currentNode->next->previous = currentNode->previous;
    }
    
    free(node);
}
void DLLRemoveNode(DLinkedList *list, DLLNode *node)
{
    if (list == NULL || list->first == NULL || node == NULL) exit(EXIT_FAILURE);
    list->size--;

    // Removing
    if (node == list->last && node == list->first)
    {
        list->first = NULL;
        list->last = NULL;
    }
    else if (node == list->first) {
        if (node->next != NULL) 
            node->next->previous = NULL;
        list->first = node->next;
    }
    else if (node == list->last)
    {
        if (node->previous != NULL) 
            node->previous->next = NULL;
        list->last = node->previous;
    }
    else
    {
        node->previous->next = node->next;
        node->next->previous = node->previous;
    }
    
    free(node);
}
void DLLRemoveAll(DLinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);

    DLLNode *current = list->first;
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
    
    DLLNode *current = list->first;

    printf("NULL <- ");
    while (current != NULL)
    {
        printf("%d", current->number);
        if (current->next != NULL) printf(" <-> ");
        current = current->next;
    }
    printf(" -> NULL\n");
}
bool DLLHasNode(DLinkedList *list, DLLNode *node)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->first;
    while (current != NULL)
    {
        if(current == node) return true;
        current = current->next;
    }
    return false;
}
DLLNode *DLLFindNode(DLinkedList *list, int value)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    DLLNode *current = list->first;
    while (current != NULL)
    {
        if(current->number == value) return current;
        current = current->next;
    }
    return NULL;
}
