#ifndef LL_STRUCT_IMP_H
#define LL_STRUCT_IMP_H

#include <stdbool.h>
#include "CallbackObj.h"


typedef struct LLNode
{
    void *data;
    LLNode *next;
} LLNode;
typedef struct LinkedList
{
    LLNode *head;
    int length;
	int data_size;
    CallbackObj callObj;
} LinkedList;


#endif