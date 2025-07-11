#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "HashTabel.h"


void InitHashTable(Element *table, int size)
{
    for (int i = 0; i < size; i++)
    {
        table[i].value = 0;
        table[i].list = NULL;
    }
}
void HTInsert(char name[], int value, Element *table ,int size)
{
    table[Hash(name, size)].value = value;
}
void HTDelete(char name[], Element *table ,int size)
{
    table[Hash(name, size)].value = 0;
}
Element *HTFind(char *name, Element *table, int size)
{
    return &table[Hash(name, size)];
}
unsigned int Hash(char *str, int size)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % size;
}
void PrintTable(Element *table, int size)
{
    printf("Start\n");
    for (int i = 0; i < size; i++)
    {
        printf("\t%i\t%d\n", i, table[i].value);
    }
    printf("End\n");
}
