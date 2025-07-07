#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "linkedList.h"


LinkedList *NewList()
{
    LinkedList *list = malloc(sizeof(*list));
    list->size = 0;
    if (list == NULL) exit(EXIT_FAILURE);
    list->first = NULL;
    
    return list;
}
void AddIn(LinkedList *list, int newNumber, int cellNum)
{
    Node *new = CreatNode(newNumber);
    if (list == NULL || new== NULL) exit(EXIT_FAILURE);
    list->size++;

    // Inserting the element 
    if(cellNum == 0){
        new->next = list->first;
        list->first = new;
        return;
    }

    Node *preElement = malloc(sizeof(*preElement));
    new->next = list->first;
    for (int i = 0; i < cellNum; i++)
    {   
        preElement = new->next;
        if (preElement == NULL) exit(EXIT_FAILURE);
        new->next = new->next->next;
    }
    
    if(cellNum == 0) list->first = new;
    preElement->next = new;
}
void Add(LinkedList *list, int newNumber)
{
    AddIn(list, newNumber, 0);
}
void AddBottom (LinkedList *list, int newNumber)
{
    AddIn(list, newNumber, list->size - 1);
}
void RemoveIn(LinkedList *list, int cellNum)
{
    if (list == NULL) exit(EXIT_FAILURE);
    list->size--;

    Node *toDelete = NULL;
    toDelete = list->first;

    if(cellNum == 0) {
        if(list->first != NULL) {
            list->first = list->first->next;
            free(toDelete);
        }
        return;
    }
    

    Node *preElement = NULL;
    for (int i = 0; i < cellNum; i++)
    {   
        if (toDelete == NULL) exit(EXIT_FAILURE);
        preElement = toDelete;
        toDelete = toDelete->next;
    }
    
    preElement->next = toDelete->next;
    free(toDelete);
}
void Remove(LinkedList *list)
{
    RemoveIn(list, 0);
}
void RemoveLast(LinkedList *list)
{
    RemoveIn(list, list->size - 1);
}
void RemoveAll(LinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);
    list->size = 0;


    Node *current = NULL;
    Node *preElement = NULL;
    current = list->first;
    while (current != NULL)
    {
        preElement = current;
        current = current->next;
        free(preElement);
    }
    list->first = NULL;
}
void PrintList(LinkedList *list)
{
    if (list == NULL) exit(EXIT_FAILURE);
    
    Node *current = list->first;
    while (current != NULL)
    {
        printf("%d -> ", current->number);
        current = current->next;
    }
    printf("NULL\n");
}
Node *FindNode(LinkedList *list, int value){
    if (list == NULL) exit(EXIT_FAILURE);
    
    Node *current = list->first;
    while (current != NULL)
    {
        if(current->number == value) return current;
        current = current->next;
    }
    return NULL;
}
Node *CreatNode(int value){
    Node *new = malloc(sizeof(Node));
    new->number = value;
    new->next = NULL;
    return new;
}
