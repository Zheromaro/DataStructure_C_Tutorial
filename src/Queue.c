#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include "Queue.h"
#include "DoubleLinkedList.h"
#include "sharedStruct/DLLStructImp.h"


Queue *NewQueue(int dataSize, CallbackObj_LL callObj){
    assert(dataSize > 0);
    return NewDLL(dataSize, callObj);
}

void Enqueue(Queue *q, void *value)
{
    assert(q != NULL);
    assert(value != NULL);

    DLLAdd(q, value);
}

void *Dequeue(Queue *q)
{
    assert(q != NULL);

    if (q->head == NULL)
        return NULL;

    void *dequeuedData = q->tail->data;
    DLLRemoveNode(q, q->tail);
    
    return dequeuedData;
}

void PrintQueue(Queue *q)
{
    assert(q != NULL);
    DLLPrint(q);
}
