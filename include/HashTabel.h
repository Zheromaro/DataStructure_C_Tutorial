#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "sharedStruct/LLStruct.h"

typedef unsigned int (HashFunction)(const char*, int);
typedef struct HashTabel HashTabel;

/*
    Creat a new HashTable
    - size : to know the size of the hash table needed
    - hf : not nesesary but for custom HashFunctions
*/
HashTabel *NewHT(uint32_t size, HashFunction *hf);
void FreeHT(HashTabel **htptr);
bool HTInsert(HashTabel *ht, const char *constKey, void *value);
void HTDelete(HashTabel *ht, const char *constKey);
bool HTHas(HashTabel *ht, const char *constKey);
void HTPrint(HashTabel *ht);

#endif 