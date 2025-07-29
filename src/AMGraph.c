#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "AMGraph.h"

struct AMGraph
{
    unsigned int numNodes;
    bool **edges;
};

AMGraph *NewAMGraph(unsigned int numNodes)
{
    AMGraph *g = malloc(sizeof(AMGraph));
    if (g == NULL) exit(EXIT_FAILURE);
    
    g->numNodes = numNodes;

    // allocate our matrix
    g->edges = calloc(sizeof(bool*), g->numNodes);
    if (g->edges == NULL)
    {
        // cleanup
        free(g);
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < g->numNodes; i++)
    {
        g->edges[i] = calloc(sizeof(bool), g->numNodes);
        if (g->edges[i] == NULL) 
        {
            // cleanup again
            FreeAMGraph(&g);
            exit(EXIT_FAILURE);
        }   
    }
    
    return g;
}
void FreeAMGraph(AMGraph **pg)
{
    AMGraph *g = *pg;
    assert(g != NULL);
    
    if (g->edges == NULL)
    {
        free(g);
        return;
    }

    for (int i = 0; i < g->numNodes; i++)
    {
        if (g->edges[i] != NULL)
        {
            free(g->edges[i]);
            g->edges[i] = NULL;
        }
        
    }
    free(g->edges);
    g->edges = NULL;
    free(g);
    *pg = NULL;
}
bool AMGraphInsertEdge(AMGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (AMGraphHasEdge(g, fromNode, toNode))
    {
        return false;
    }

    g->edges[fromNode][toNode] = true;
    return true;
}
bool AMGraphRemoveEdge(AMGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (AMGraphHasEdge(g, fromNode, toNode))
    {
        g->edges[fromNode][toNode] = false;
        return true;
    }

    return false;
}
bool AMGraphHasEdge(AMGraph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    return g->edges[fromNode][toNode];
}
void AMGraphPrint(AMGraph *g)
{
    printf("digraph {\n");

    for (int from = 0; from < g->numNodes; from++)
    {
        for (int to = 0; to < g->numNodes; to++)
        {
            if (g->edges[from][to])
            {
                printf("%d -> %d;\n", from, to);
            }
        }
    }
    printf("}\n");
}
