#include <stdio.h>
#include "linkedList.h"
#include "Stack.h"
#include "Queue.h"

int main()
{
    Queue *myQueue = NewQueue(); // See the previous chapter
    enqueue(myQueue, 4);
    enqueue(myQueue, 8);
    enqueue(myQueue, 15);
    enqueue(myQueue, 16);
    enqueue(myQueue, 23);
    enqueue(myQueue, 42);
    printf("\nStack's state :\n");
    PrintQueue(myQueue);
    printf("I unstack %d\n", dequeue(myQueue));
    printf("I unstack %d\n", dequeue(myQueue));
    printf("\nStack's state :\n");
    PrintQueue(myQueue);
    return 0;
}