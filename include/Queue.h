#ifndef QUEUE_H
#define QUEUE_H

#include <limits.h>
#include "MainStruct.h"

#define QUEUE_EMPTY INT_MIN

typedef DLLNode QueueElement;
typedef DLinkedList Queue;

Queue *NewQueue();
void Enqueue(Queue *q, int newNumber);
int Dequeue(Queue *q);
void PrintQueue(Queue *q);

#endif