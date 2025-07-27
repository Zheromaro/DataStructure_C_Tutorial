#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include "Stack.h"
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"

Stack *NewStack(int dataSize, CallbackObj_LL callObj)
{   
    assert(dataSize > 0);
    return NewLL(dataSize, callObj);
}
void Puch(Stack *stack, void *value)
{
    assert(stack != NULL);
    assert(value != NULL);

    LLAdd(stack, value);
}
void *Pop(Stack *stack)
{
    assert(stack != NULL);

    if (stack->head == NULL)
        return NULL;
    
    void *result = stack->head->data;
    LLRemoveNode(stack, stack->head);
    
    return result;
}
void PrintStack(Stack *stack)
{
    assert(stack != NULL);
    LLPrint(stack);
}
