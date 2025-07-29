#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
#include "ALGraph.h"

typedef struct ALEntry
{
    LinkedList *list;
} ALEntry;
typedef struct ALGraph
{
    unsigned int numNodes;
    ALEntry **elements;
} HashTabel;

bool CompareALEntry(void *a, void *b);

ALGraph *NewALGraph(int numNodes)
{
    assert(numNodes > 0);

    ALGraph *g = malloc(sizeof(ALGraph));
    if (g == NULL) exit(EXIT_FAILURE);
    
    g->numNodes = numNodes;
    g->elements = calloc(sizeof(ALEntry*), g->numNodes); // note : calloc zeros out the memory
    for (int i = 0; i < g->numNodes; i++)
    {
        g->elements[i] = malloc(sizeof(ALEntry));
        if (g->elements[i] == NULL) exit(EXIT_FAILURE);
        
        CallbackObj_LL callObj = {NULL, NULL, NULL};
        callObj.callbackCompare = CompareALEntry;
        g->elements[i]->list = NewLL(sizeof(int), callObj);
    }
    
    return g;
}
void FreeALGraph(ALGraph **gptr)
{
    assert(gptr != NULL);
    assert(*gptr != NULL);

    ALGraph *g = *gptr;
    
    LinkedList *list = NULL;
    for (int i = 0; i < g->numNodes; i++)
    {
        list = g->elements[i]->list;
        if (list != NULL)
            FreeLL(&list);
        
        free(g->elements[i]);
        g->elements[i] = NULL;
    }
    
    free(g->elements);
    g->elements = NULL;
    free(g);
    *gptr = NULL;
}
bool ALGraphInsertEdge(ALGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (ALGraphHasEdge(g, fromNode, toNode))
    {
        return false;
    }
    
    LLAdd(g->elements[fromNode]->list, &toNode);
    return true;
}
bool ALGraphRemoveEdge(ALGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (ALGraphHasEdge(g, fromNode, toNode))
    {
        LLRemove(g->elements[fromNode]->list, &toNode);
        return true;
    }

    return false;
}
bool ALGraphHasEdge(ALGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    return LLHas(g->elements[fromNode]->list, &toNode);
}
void ALGraphPrint(ALGraph *g)
{
    printf("digraph {\n");

    for (int from = 0; from < g->numNodes; from++)
    {
        LinkedList *list = g->elements[from]->list;
        if (list->head != NULL)
        {
            LLPrint(list);
        }
    }
    printf("}\n");
}

// private
bool CompareALEntry(void *a, void *b)
{
    return  *(int*)a == *(int*)b;
}