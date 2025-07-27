#ifndef CALLBACK_OBJ_H
#define CALLBACK_OBJ_H

#include <stdbool.h>

typedef void(*CallbackFree)(void *);
typedef void(*CallbackPrint)(void *);
typedef bool(*CallbackCompare)(void *a, void *b);

/*  Has those Callbacks 

    - CallbackFree : 
        not necessary for simple type
        add "free_callback" if you want to free variables in complex struct
    - CallbackPrint : 
        "##Print" Will print the address of node->data in console
        add "print_callback" if you want to print other values
    - CallbackCompare : 
        "##Has", "##FindNode" and "##Remove" will look for node with the same data pointer 
        add "compare_callback" if you want to compare different things
*/
typedef struct CallbackObj_LL
{
	CallbackFree callbackFree;
	CallbackPrint callbackPrint;
	CallbackCompare callbackCompare;
} CallbackObj;


#endif 