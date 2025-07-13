#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Stack.h"
#include "LinkedList.h"

#define STACK_EMPTY INT_MIN

Stack *NewStack()
{   
    return NewList();
}
void Puch(Stack *stack, int value)
{
    LLAdd(stack, value);
}
int Pop(Stack *stack)
{
    if (stack == NULL) exit(EXIT_FAILURE);

    if (stack->first == NULL)
        return STACK_EMPTY;
    
    int result = result = stack->first->number;
    LLRemoveNode(stack, stack->first);
    
    return result;
}
void PrintStack(Stack *stack)
{
    if (stack == NULL) exit(EXIT_FAILURE);
    LLPrint(stack);
}
