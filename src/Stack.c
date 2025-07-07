#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Stack.h"

struct Node
{
    int number;
    Node *next;
};

struct Stack
{
    Node *first;
};


Stack *NewStack()
{
    Stack *stack = malloc(sizeof(*stack));
    Node *element = malloc(sizeof(*element));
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
    Node *new = malloc(sizeof(*new));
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
    Node *unstackedElement = stack->first;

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
    Node *current = stack->first;
    while (current != NULL)
    {
        printf("%d\n", current->number);
        current = current ->next;
    }
    printf("\n");
}
