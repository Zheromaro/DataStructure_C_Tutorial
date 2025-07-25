#include <stdio.h>
#include <stddef.h>
#include <assert.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
#include "HashTabel.h"


typedef struct Entry
{
    char *key;
    size_t keylength;
    LinkedList *list;
} Entry;
typedef struct HashTabel
{
    unsigned int size;
    HashFunction *hash;
    Entry **elements;
} HashTabel;

unsigned int Hash(const char *key, int size);
unsigned int GetHashIndex(HashTabel *ht, const char *key);


HashTabel *NewHT(unsigned int size, HashFunction *hf)
{
    HashTabel *ht = malloc(sizeof(HashTabel));
    ht->size = size;
    ht->hash = hf;
    // note : calloc zeros out the memory
    ht->elements = calloc(sizeof(Entry*), ht->size);
    
    // make this work also :p
    //LinkedList *list = NULL;
    //for (int i = 0; i < ht->size; i++)
    //{
    //    list = ht->elements[i]->list;
    //    if (list != NULL)
    //        NewLL(list);
    //        
    //}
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
bool HTInsert(HashTabel *ht, const char *key, void *value)
{
    assert(ht != NULL);

    if (key == NULL || value == NULL) return false;
    size_t index = GetHashIndex(ht, key); 
    
    if (HTHas(ht, key) != false) return false;

    // creat new entry & insert
    Entry *e = malloc(sizeof(Entry));
    LLAdd(e->list, value);
    e->key = malloc(strlen(key)+1);
    strcpy(e->key, key);

    return true;
}
void HTDelete(HashTabel *ht, const char *key)
{
    assert(ht != NULL);

    if (key == NULL) return false;
    size_t index = GetHashIndex(ht, key); 

    LinkedList *list = ht->elements[index]->list;
    // TODO : make this work :p 
    LLRemove(list, ht->elements[index]);
}
bool HTHas(HashTabel *ht, const char *key)
{
    assert(ht != NULL);

    if (key == NULL) return false;
    size_t index = GetHashIndex(ht, key); 

    LinkedList *list = ht->elements[index]->list;
    // TODO : make this work :p 
    return LLHas(list, ht->elements[index]);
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
unsigned int Hash(const char *key, int size){
    unsigned long hash = 5381;
    int c;

    while (c = *key++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % size;
}
unsigned int GetHashIndex(HashTabel *ht, const char *key)
{
    if (ht->hash == NULL)
    {
        Hash(key, ht->size);
    }
    else
    {
        ht->hash(key, ht->size);
    }
    
}
