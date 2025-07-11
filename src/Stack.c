#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Stack.h"

struct LLNode
{
    int number;
    LLNode *next;
};

struct Stack
{
    LLNode *first;
};


Stack *NewStack()
{
    Stack *stack = malloc(sizeof(*stack));
    LLNode *element = malloc(sizeof(*element));
    if (stack == NULL || element == NULL)
    {
        exit(EXIT_FAILURE);
    }
    element->number = 0;
    element->next = NULL;
    stack->first = element;
    
    return stack;
}
void stack(Stack *stk, int newNumber)
{
    LLNode *new = malloc(sizeof(*new));
    if (stk == NULL || new == NULL)
    {
        exit(EXIT_FAILURE);
    }
    new->number = newNumber;
    new->next = stk->first;
    stk->first = new;
}
int unstack(Stack *stack)
{
    if (stack == NULL)
    {
        exit(EXIT_FAILURE);
    }
    int unstackedNumber = 0;
    LLNode *unstackedElement = stack->first;

    if (stack->first != NULL)
    {
        unstackedNumber = unstackedElement->number;
        stack->first = unstackedElement->next;
        free(unstackedElement);
    }
    return unstackedNumber;
}
void PrintStack(Stack *stack)
{
    if (stack == NULL)
    {
        exit(EXIT_FAILURE);
    }
    LLNode *current = stack->first;
    while (current != NULL)
    {
        printf("%d\n", current->number);
        current = current ->next;
    }
    printf("\n");
}
