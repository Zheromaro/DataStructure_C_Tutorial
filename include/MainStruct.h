#ifndef MAIN_STRUCT_H
#define MAIN_STRUCT_H

typedef struct LLNode LLNode;
struct LLNode
{
    int number;
    LLNode *next;
};
typedef struct LinkedList LinkedList;
struct LinkedList
{
    LLNode *first;
    int size;
};


typedef struct DLLNode DLLNode;
struct DLLNode
{
    int number;
    DLLNode *next;
    DLLNode *previous;
};
typedef struct DLinkedList DLinkedList;
struct DLinkedList
{
    DLLNode *first;
    DLLNode *last;
    int size;
};

#endif