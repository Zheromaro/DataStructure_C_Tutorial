#include <stdio.h>
#include "linkedList.h"

int main()
{
    List *myList = Init();
    Add(myList, 1);
    Add(myList, 2);
    Add(myList, 3);
    Add(myList, 4);
    Add(myList, 5);
    Add(myList, 6);
    PrintList(myList);
    printf("list size is : %d\n", GetSize(myList));
    
}