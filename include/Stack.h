#ifndef STACK_H
#define STACK_H

#include <limits.h>
#include "CallbackObj.h"
#include "sharedStruct/LLStruct.h"

#define STACK_EMPTY INT_MIN

typedef LLNode StackElement;
typedef LinkedList Stack;

Stack *NewStack(int dataSize, CallbackObj callObj);
void Puch(Stack *stack, void *value);
void *Pop(Stack *stack);
void PrintStack(Stack *stack);

#endif 