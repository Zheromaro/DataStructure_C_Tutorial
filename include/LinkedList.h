#include <stdbool.h>

typedef struct LLNode LLNode;
struct LLNode
{
    int number;
    LLNode *next;
};
typedef struct LinkedList LinkedList;
struct LinkedList
{
    LLNode *first;
    int size;
};

LinkedList *NewList();
LLNode *NewLLNode(int value);
void LLAdd(LinkedList *list, LLNode *newNode);
void LLAddAfter(LinkedList *list, LLNode *node, LLNode *newNode);
void LLAddBefore (LinkedList *list, LLNode *node, LLNode *newNode);
void LLRemove(LinkedList *list, LLNode **node);
void LLRemoveAll(LinkedList *list);
void PrintList(LinkedList *list);
bool FindLLNode(LinkedList *list, LLNode *node);