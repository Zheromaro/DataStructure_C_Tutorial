#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Graph.h"

struct Graph
{
    int numNodes;
    bool **edges;
};

Graph *NewGraph(int numNodes)
{
    Graph *g = malloc(sizeof(Graph));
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
            FreeGraph(&g);
            exit(EXIT_FAILURE);
        }   
    }
    
    return g;
}
void FreeGraph(Graph **pg)
{
    Graph *g = *pg;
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
bool GraphInsertEdge(Graph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (GraphHasEdge(g, fromNode, toNode))
    {
        return false;
    }

    g->edges[fromNode][toNode] = true;
    return true;
}
bool GraphRemoveEdge(Graph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    if (GraphHasEdge(g, fromNode, toNode))
    {
        g->edges[fromNode][toNode] = false;
        return true;
    }

    return false;
}
bool GraphHasEdge(Graph *g, unsigned int fromNode, unsigned int toNode)
{
    assert(g != NULL);
    assert(fromNode < g->numNodes);
    assert(toNode < g->numNodes);

    return g->edges[fromNode][toNode];
}
void GraphPrint(Graph *g)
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
