#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Queue.h"
#include "DoubleLinkedList.h"


Queue *NewQueue(){
    return NewDList();
}

void Enqueue(Queue *q, int value)
{
    if (q == NULL) exit(EXIT_FAILURE);

    DLLAdd(q, value);
}

int Dequeue(Queue *q)
{
    if (q == NULL) exit(EXIT_FAILURE);

    if (q->first == NULL)
        return QUEUE_EMPTY;

    int dequeuedNumber = q->last->number;
    DLLRemoveNode(q, q->last);
    
    return dequeuedNumber;
}

void PrintQueue(Queue *q)
{
    PrintQueue(q);
}
