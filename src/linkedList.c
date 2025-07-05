#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "linkedList.h"

struct List
{
    Element *first;
    int elementNum;
};
struct Element
{
    int number;
    Element *next;
}; 

List *NewList()
{
    List *list = malloc(sizeof(*list));
    list->elementNum = 0;
    Element *element = malloc(sizeof(*element));
    if (list == NULL || element == NULL)
    {
        exit(EXIT_FAILURE);
    }
    element->number = 0;
    element->next = NULL;
    list->first = element;
    
    return list;
}
void Release(List *list)
{
    list->elementNum = 0;
    if (list == NULL)
    {
        exit(EXIT_FAILURE);
    }

    Element *current = malloc(sizeof(*current));
    Element *preElement = malloc(sizeof(*preElement));
    current = list->first;
    while (current != NULL)
    {
        preElement = current;
        current = current->next;
        free(preElement);
    }
    list->first = NULL;
}
void AddIn(List *list, int newNumber, int cellNum)
{
    // Creating a new element
    list->elementNum++;
    Element *new = malloc(sizeof(*new));
    if (list == NULL || new== NULL)
    {
        exit(EXIT_FAILURE);
    }
    new->number = newNumber;
    // Inserting the element 
    Element *preElement = malloc(sizeof(*preElement));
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
void Add(List *list, int newNumber)
{
    // Creating a new element
    list->elementNum++;
    Element *new = malloc(sizeof(*new));
    if (list == NULL || new== NULL)
    {
        exit(EXIT_FAILURE);
    }
    new->number = newNumber;
    // Inserting the element at the beginning of the list
    new->next = list->first;
    list->first = new;
}
void RemoveIn(List *list, int cellNum)
{
    list->elementNum--;
    Element *toDelete = malloc(sizeof(*toDelete));
    if (list == NULL || toDelete== NULL)
    {
        exit(EXIT_FAILURE);
    }

    Element *preElement = malloc(sizeof(*preElement));
    toDelete = list->first;
    for (int i = 0; i < cellNum; i++)
    {   
        if (toDelete == NULL) exit(EXIT_FAILURE);
        preElement = toDelete;
        toDelete = toDelete->next;
    }
    
    if(cellNum == 0) list->first = toDelete->next;
    preElement->next = toDelete->next;
    free(toDelete);
}
void Remove(List *list)
{
    list->elementNum--;
    if (list == NULL)
    {
        exit(EXIT_FAILURE);
    }
    if (list->first != NULL)
    {
        Element *toDelete = list->first;
        list->first = list->first->next;
        free(toDelete);
    }
}
void PrintList(List *list)
{
    if (list == NULL)
    {
        exit(EXIT_FAILURE);
    }
    Element *current = list->first;
    while (current != NULL)
    {
        printf("%d -> ", current->number);
        current = current->next;
    }
    printf("NULL\n");
}
int GetSize(List *list)
{
    return list->elementNum;
}
