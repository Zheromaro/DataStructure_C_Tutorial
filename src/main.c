#include <stdio.h>
#include "linkedList.h"

int main()
{
    LinkedList *list = NewList();
    Add(list, 4);
    Add(list, 8);
    Add(list, 15);
    Add(list, 28);
    Add(list, 36);
    Add(list, 42);
    AddBottom(list, 11111);
    printf("the searched num is : %d\n", FindNode(list, 8)->number);
    PrintList(list);
    return 0;
}