#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include "LinkedList.h"

typedef struct Element Element;
struct Element
{
    int value;
    LinkedList *list;
};


void InitHashTable(Element *table, int size);
void HTInsert(char *name, int value ,Element *table ,int size);
void HTDelete(char *name, Element *table ,int size);
Element *HTFind(char *name, Element *table ,int size);
void PrintTable(Element *table, int size);
unsigned int Hash(char *str, int size);

#endif 