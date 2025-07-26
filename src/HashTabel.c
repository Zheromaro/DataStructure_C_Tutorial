#include <stdio.h>
#include <stddef.h>
#include <assert.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
#include "HashTabel.h"

typedef struct HTNode
{
    char *key;
    void *value;
} HTNode;
typedef struct Entry
{
    LinkedList *list;
} Entry;
typedef struct HashTabel
{
    unsigned int size;
    HashFunction *hash;
    Entry **elements;
} HashTabel;

unsigned int Hash(const char *keyConst, int size);
unsigned int GetHashIndex(HashTabel *ht, const char *keyConst);
bool CompareHTNode(void *a, void *b);


HashTabel *NewHT(unsigned int size, HashFunction *hf)
{
    CallbackObj callObj = {NULL, NULL, NULL};
    callObj.callbackCompare = CompareHTNode;

    HashTabel *ht = malloc(sizeof(HashTabel));
    ht->size = size;
    ht->hash = hf;
    // note : calloc zeros out the memory
    ht->elements = calloc(sizeof(Entry*), ht->size);
    
    LinkedList *list = NULL;
    for (int i = 0; i < ht->size; i++)
    {
        list = ht->elements[i]->list;
        if (list != NULL)
            NewLL(sizeof(HTNode), callObj);
            
    }
    return ht;
}
void FreeHT(HashTabel *ht)
{
    assert(ht != NULL);

    LinkedList *list = NULL;
    for (int i = 0; i < ht->size; i++)
    {
        list = ht->elements[i]->list;
        if (list != NULL)
            FreeLL(&list);
    }
    
    free(ht->elements);
    free(ht);
}
bool HTInsert(HashTabel *ht, const char *keyConst, void *value)
{
    assert(ht != NULL);

    if (keyConst == NULL || value == NULL) return false;
    size_t index = GetHashIndex(ht, keyConst); 
    
    if (HTHas(ht, keyConst) != false) return false;

    // creat new node
    HTNode *node = malloc(sizeof(HTNode));
    if (node == NULL) exit(EXIT_FAILURE);
    
    // assign new node
    node->key = malloc(strlen(keyConst)+1);
    if (node->key == NULL) exit(EXIT_FAILURE);
    strcpy(node->key, keyConst);
    node->value = value;

    // insert new node in LinkedList
    LLAdd(ht->elements[index]->list, node);

    // free new node (not needed)
    free(node);
    node = NULL;

    return true;
}
void HTDelete(HashTabel *ht, const char *keyConst)
{
    assert(ht != NULL);
    assert(keyConst != NULL);

    size_t index = GetHashIndex(ht, keyConst); 
    char *key = strcpy(key, keyConst);

    LinkedList *list = ht->elements[index]->list;
    LLRemove(list, key); 
}
bool HTHas(HashTabel *ht, const char *keyConst)
{
    assert(ht != NULL);
    assert(keyConst != NULL);

    size_t index = GetHashIndex(ht, keyConst); 
    char *key = strcpy(keyConst, keyConst);

    LinkedList *list = ht->elements[index]->list;
    return LLHas(list, key);
}
void HTPrint(HashTabel *ht)
{
    assert(ht != NULL);

    printf("Start Table\n");
    for (int i = 0; i < ht->size; i++)
    {
        printf("\t%i\t", i);
        LLPrint(ht->elements[i]->list);
    }
    printf("End Table\n");
}


// private
unsigned int Hash(const char *keyConst, int size){
    unsigned long hash = 5381;
    int c;

    while (c = *keyConst++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % size;
}
unsigned int GetHashIndex(HashTabel *ht, const char *keyConst)
{
    if (ht->hash == NULL)
    {
        Hash(keyConst, ht->size);
    }
    else
    {
        ht->hash(keyConst, ht->size);
    }
    
}
bool CompareHTNode(void *a, void *b){
    return strcmp(((HTNode*)a)->key, ((char*)b));
}