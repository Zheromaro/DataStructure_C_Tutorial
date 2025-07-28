#include <stdio.h>
#include <stddef.h>
#include <assert.h>    
#include <string.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
#include "HashTabel.h"

typedef struct HTNode
{
    char *key;
    void *value;
} HTNode;
typedef struct HTEntry
{
    LinkedList *list;
} HTEntry;
typedef struct HashTabel
{
    unsigned int size;
    CallbackObj_HT callObj;
    HTEntry **elements;
} HashTabel;

unsigned int Hash(const char *constKey, int size);
unsigned int GetHashIndex(HashTabel *ht, const char *constKey);
bool CompareHTNode(void *a, void *b);


HashTabel *NewHT(unsigned int size, CallbackObj_HT callObj)
{
    assert(size > 0);

    CallbackObj_LL callObjLL = {NULL, NULL, NULL};
    callObjLL.callbackCompare = CompareHTNode;
    callObjLL.callbackFree = callObj.callbackFree;
    callObjLL.callbackPrint = callObj.callbackPrint;

    HashTabel *ht = malloc(sizeof(HashTabel));
    if (ht == NULL) exit(EXIT_FAILURE);
    
    ht->size = size;
    ht->callObj.callbackFree = callObj.callbackFree;
    ht->callObj.callbackPrint = callObj.callbackPrint;
    ht->callObj.callbackHash = callObj.callbackHash;
    // note : calloc zeros out the memory
    ht->elements = calloc(sizeof(HTEntry*), ht->size);
    
    LinkedList *list = NULL;
    for (int i = 0; i < ht->size; i++)
    {
        ht->elements[i] = malloc(sizeof(HTEntry));
        if (ht->elements[i] == NULL) exit(EXIT_FAILURE);

        ht->elements[i]->list = NewLL(sizeof(HTNode), callObjLL);    
    }
    return ht;
}
void FreeHT(HashTabel **htptr)
{
    assert(htptr != NULL);
    assert(*htptr != NULL);

    HashTabel *ht = *htptr;

    LinkedList *list = NULL;
    for (int i = 0; i < ht->size; i++)
    {
        list = ht->elements[i]->list;
        if (list != NULL)
            FreeLL(&list);
        
        free(ht->elements[i]);
        ht->elements[i] = NULL;
    }
    
    free(ht->elements);
    ht->elements = NULL;
    free(ht);
    *htptr = NULL;
}
bool HTInsert(HashTabel *ht, const char *constKey, void *value)
{
    assert(ht != NULL);

    if (constKey == NULL || value == NULL) return false;
    size_t index = GetHashIndex(ht, constKey); 
    
    if (HTHas(ht, constKey) != false) return false;

    // creat new node
    HTNode *node = malloc(sizeof(HTNode));
    if (node == NULL) exit(EXIT_FAILURE);
    
    // assign new node
    node->key = malloc(strlen(constKey)+1);
    if (node->key == NULL) exit(EXIT_FAILURE);
    strcpy(node->key, constKey);
    node->value = value;

    // insert new node in LinkedList
    LLAdd(ht->elements[index]->list, node);

    // free new node (not needed)
    free(node);
    node = NULL;

    return true;
}
void HTDelete(HashTabel *ht, const char *constKey)
{
    assert(ht != NULL);
    assert(ht->elements != NULL);
    assert(constKey != NULL);

    size_t index = GetHashIndex(ht, constKey); 
    char *key = strdup(constKey);
    if (key == NULL) exit(EXIT_FAILURE);
    LinkedList *list = ht->elements[index]->list;

    LLRemove(list, key); 
}
bool HTHas(HashTabel *ht, const char *constKey)
{
    assert(ht != NULL);
    assert(constKey != NULL);
    assert(ht->elements != NULL);

    size_t index = GetHashIndex(ht, constKey); 
    char *key = strdup(constKey);
    if (key == NULL) exit(EXIT_FAILURE);
    LinkedList *list = ht->elements[index]->list;

    return LLHas(list, key);
}
void HTPrint(HashTabel *ht)
{
    assert(ht != NULL);

    printf("Start Table\n");
    for (int i = 0; i < ht->size; i++)
    {
        LinkedList *list = ht->elements[i]->list;
        if (list->head == NULL) continue;
        printf("\t%i\t", i);
        LLPrint(list);
    }
    printf("End Table\n");
}


// private
unsigned int Hash(const char *constKey, int size)
{
    unsigned long hash = 5381;
    int c;

    while (c = *constKey++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % size;
}
unsigned int GetHashIndex(HashTabel *ht, const char *constKey)
{
    if (ht->callObj.callbackHash == NULL)
    {
        Hash(constKey, ht->size);
    }
    else
    {
        ht->callObj.callbackHash(constKey, ht->size);
    }
}
bool CompareHTNode(void *a, void *b)
{
    return !strcmp(((HTNode*)a)->key, ((char*)b));
}
