#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "sharedStruct/LLStruct.h"

typedef int (HashFunction)(const char*, int);
typedef struct HashTabel HashTabel;


HashTabel *NewHT(uint32_t size, HashFunction *hf);
void FreeHT(HashTabel *ht);
bool HTInsert(HashTabel *ht, const char *keyConst, void *value);
void HTDelete(HashTabel *ht, const char *keyConst);
bool HTHas(HashTabel *ht, const char *keyConst);
void HTPrint(HashTabel *ht);

#endif 