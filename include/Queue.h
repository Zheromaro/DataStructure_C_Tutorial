#ifndef QUEUE_H
#define QUEUE_H

#include <limits.h>
#include "CallbackObj.h"
#include "sharedStruct/DLLStruct.h"

typedef DLLNode QueueElement;
typedef DLinkedList Queue;


Queue *NewQueue(int dataSize, CallbackObj callObj);
void Enqueue(Queue *q, void *value);
void *Dequeue(Queue *q);
void PrintQueue(Queue *q);

#endif