#include <gtest/gtest.h>


extern "C" {
#include "Graph.h"
}

struct Graph
{
    int numNodes;
    bool **edges;
};

TEST(Graph, NewGraph) {
    // arrange
    Graph *g = NULL;
    int numNodes = 20;

    // act
    g = NewGraph(numNodes);

    // expect
    ASSERT_NE(g, nullptr);
    EXPECT_EQ(g->numNodes, numNodes);
    for (int from = 0; from < g->numNodes; from++)
    {
        for (int to = 0; to < g->numNodes; to++)
        {
            if (g->edges[from][to])
            {
                EXPECT_FALSE(g->edges[from][to]);
            }
        }
    }
}

TEST(Graph, FreeGraph) {
    // arrange
    Graph *g = NewGraph(20);

    // act
    FreeGraph(&g);

    // expect
    EXPECT_EQ(g, nullptr);
}

TEST(Graph, GraphInsertEdge) {
    // arrange
    Graph *g = NewGraph(20);

    // act
    GraphInsertEdge(g, 0, 1);
    GraphInsertEdge(g, 0, 0);
    GraphInsertEdge(g, 5, 3);

    // expect
    for (int from = 0; from < g->numNodes; from++)
    {
        for (int to = 0; to < g->numNodes; to++)
        {
            if (g->edges[from][to])
            {
                if(from == 0 && to == 0 ||
                   from == 0 && to == 1 ||
                   from == 5 && to == 3)
                    EXPECT_TRUE(g->edges[from][to]);
                else
                    EXPECT_FALSE(g->edges[from][to]);
            }
        }
    }
}

TEST(Graph, GraphRemoveEdge) {
    // arrange
    Graph *g = NewGraph(20);
    GraphInsertEdge(g, 0, 1);
    GraphInsertEdge(g, 0, 0);
    GraphInsertEdge(g, 5, 3);

    // act
    GraphRemoveEdge(g, 0, 1);

    // expect
    for (int from = 0; from < g->numNodes; from++)
    {
        for (int to = 0; to < g->numNodes; to++)
        {
            if (g->edges[from][to])
            {
                if(from == 0 && to == 0 ||
                   from == 5 && to == 3)
                    EXPECT_TRUE(g->edges[from][to]);
                else
                    EXPECT_FALSE(g->edges[from][to]);
            }
        }
    }
}

TEST(Graph, GraphHasEdge) {
    // arrange
    Graph *g = NewGraph(20);
    GraphInsertEdge(g, 0, 1);
    GraphInsertEdge(g, 0, 0);
    bool have1 = true;
    bool have2 = true;
    bool have3 = true;

    // act
    have1 = GraphHasEdge(g, 0, 0);
    have2 = GraphHasEdge(g, 0, 1);
    have3 = GraphHasEdge(g, 1, 2);

    // expect
    EXPECT_TRUE(have1);
    EXPECT_TRUE(have2);
    EXPECT_FALSE(have3);
}
