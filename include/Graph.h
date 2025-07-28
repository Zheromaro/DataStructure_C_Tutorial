#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct Graph Graph;

Graph *NewGraph(int numNodes);
void FreeGraph(Graph **pg);
bool GraphInsertEdge(Graph *g, unsigned int fromNode, unsigned int toNode);
bool GraphRemoveEdge(Graph *g, unsigned int fromNode, unsigned int toNode);
bool GraphHasEdge(Graph *g, unsigned int fromNode, unsigned int toNode);
void GraphPrint(Graph *g);

#endif 