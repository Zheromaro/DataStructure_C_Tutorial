#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
#include "ALGraph.h"

typedef struct ALVertex
{   
    LinkedList *list;
} ALVertex;
typedef struct ALGraph
{
    unsigned int numNodes;
    ALVertex **elements;
} HashTabel;

bool CompareALVertex(void *a, void *b);
void PrintALVertex(void *a);

ALGraph *NewALGraph(int numNodes)
{
    assert(numNodes > 0);

    ALGraph *g = malloc(sizeof(ALGraph));
    if (g == NULL) exit(EXIT_FAILURE);
    
    g->numNodes = numNodes;
    g->elements = calloc(sizeof(ALVertex*), g->numNodes); // note : calloc zeros out the memory
    for (int i = 0; i < g->numNodes; i++)
    {
        g->elements[i] = malloc(sizeof(ALVertex));
        if (g->elements[i] == NULL) exit(EXIT_FAILURE);
        
        CallbackObj_LL callObj = {NULL, NULL, NULL};
        callObj.callbackCompare = CompareALVertex;
        callObj.callbackPrint = PrintALVertex;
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
            printf("%d : ", from);
            LLPrint(list);
        }
    }
    printf("}\n");
}

// private
void PrintALVertex(void *a){
    printf("%d", *(int*)a);
}
bool CompareALVertex(void *a, void *b)
{
    return  *(int*)a == *(int*)b;
}