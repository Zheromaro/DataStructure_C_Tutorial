#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Queue.h"

struct Element
{
    int number;
    Element *next;
};
struct Queue
{
    Element *first;
};

Queue *NewQueue(){
    Queue *q = malloc(sizeof(*q));
    Element *element = malloc(sizeof(*element));
    if (q == NULL || element == NULL)
    {
        exit(EXIT_FAILURE);
    }
    element->number = 0;
    element->next = NULL;
    q->first = element;
    
    return q;
}

void enqueue(Queue *q, int newNumber)
{
    Element *new = malloc(sizeof(*new));
    if (q == NULL || new == NULL)
    {
        exit(EXIT_FAILURE);
    }
    new->number = newNumber;
    new->next = NULL;
    if (q->first != NULL) // The queue is not empty
    {
        // We move to the end of the queue
        Element *currentElement = q->first;
        while (currentElement->next != NULL)
        {
            currentElement = currentElement->next;
        }
        currentElement->next = new;
    }
    else /*The queue is empty, it’s our first element */
    {
        q->first = new;
    }
}

int dequeue(Queue *queue)
{
    if (queue == NULL)
    {
        exit(EXIT_FAILURE);
    }
    int dequeuedNumber = 0;
    // We verify if there’s something to dequeue
    if (queue->first != NULL)
    {
        Element *dequeuedElement = queue->first;
        dequeuedNumber = dequeuedElement->number;
        queue->first = dequeuedElement->next;
        free(dequeuedElement);
    }
    return dequeuedNumber;
}

void PrintQueue(Queue *q)
{
    if (q == NULL)
    {
        exit(EXIT_FAILURE);
    }
    
    if (q->first != NULL) // The queue is not empty
    {
        // We move to the end of the queue
        Element *currentElement = q->first;
        printf("%d ", currentElement->number);
        while (currentElement->next != NULL)
        {
            currentElement = currentElement->next;
            printf("%d ", currentElement->number);
        }
    }
    else /*The queue is empty, it’s our first element */
    {
        printf("NULL");
    }
    printf("\n");
}
