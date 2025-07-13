#ifndef STACK_H
#define STACK_H

#include <limits.h>
#include "MainStruct.h"

#define STACK_EMPTY INT_MIN

typedef LLNode StackElement;
typedef LinkedList Stack;

Stack *NewStack();
void Puch(Stack *stack, int value);
int Pop(Stack *stack);
void PrintStack(Stack *stack);

#endif 