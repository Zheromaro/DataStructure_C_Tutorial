#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct Graph Graph;

Graph *NewGraph(int numNodes);
void GraphPrint(Graph *g);
void GraphDestroy(Graph **pg);
bool GraphAddEdge(Graph *g, unsigned int fromNode, unsigned toNode);
bool GraphHasEdge(Graph *g, unsigned int fromNode, unsigned toNode);

#endif 