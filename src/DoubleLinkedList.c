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
    DLLNode *node = malloc(sizeof(*node));
    if (node == NULL) exit(EXIT_FAILURE);
    node->number = value;
    node->next = NULL;
    node->previous = NULL;

    return node;
}
void DLLAdd(DLinkedList *list, DLLNode *newNode)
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
void DLLRemove(DLinkedList *list, DLLNode **pnode)
{
    DLLNode *node = *pnode;
    if (list == NULL || list->first == NULL || node == NULL) exit(EXIT_FAILURE);
    list->size--;

    // Removing
    if (node == list->last && node == list->first)
    {
        list->first = NULL;
        list->last = NULL;
    }
    else if (node == list->first) {
        list->first = node->next;
        if (node->next != NULL) 
            node->next->previous = NULL;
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
    *pnode = NULL;
}
void DLLRemoveAll(DLinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);

    DLLNode *current = list->first;
    while (current->next != NULL)
    {
        current = current->next;
        DLLRemove(list, &current->previous);
    }
    DLLRemove(list, &current);
}
void PrintDList(DLinkedList *list)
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
bool FindDLLNode(DLinkedList *list, DLLNode *node)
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
