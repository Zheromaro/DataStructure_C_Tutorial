#include <gtest/gtest.h>


extern "C" {
#include "AMGraph.h"
}

struct AMGraph
{
    int numNodes;
    bool **edges;
};

TEST(AMGraph, NewAMGraph) {
    // arrange
    AMGraph *g = NULL;
    int numNodes = 20;

    // act
    g = NewAMGraph(numNodes);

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

TEST(AMGraph, FreeAMGraph) {
    // arrange
    AMGraph *g = NewAMGraph(20);

    // act
    FreeAMGraph(&g);

    // expect
    EXPECT_EQ(g, nullptr);
}

TEST(AMGraph, AMGraphInsertEdge) {
    // arrange
    AMGraph *g = NewAMGraph(20);

    // act
    AMGraphInsertEdge(g, 0, 1);
    AMGraphInsertEdge(g, 0, 0);
    AMGraphInsertEdge(g, 5, 3);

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

TEST(AMGraph, AMGraphRemoveEdge) {
    // arrange
    AMGraph *g = NewAMGraph(20);
    AMGraphInsertEdge(g, 0, 1);
    AMGraphInsertEdge(g, 0, 0);
    AMGraphInsertEdge(g, 5, 3);

    // act
    AMGraphRemoveEdge(g, 0, 1);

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

TEST(AMGraph, AMGraphHasEdge) {
    // arrange
    AMGraph *g = NewAMGraph(20);
    AMGraphInsertEdge(g, 0, 1);
    AMGraphInsertEdge(g, 0, 0);
    bool have1 = true;
    bool have2 = true;
    bool have3 = true;

    // act
    have1 = AMGraphHasEdge(g, 0, 0);
    have2 = AMGraphHasEdge(g, 0, 1);
    have3 = AMGraphHasEdge(g, 1, 2);

    // expect
    EXPECT_TRUE(have1);
    EXPECT_TRUE(have2);
    EXPECT_FALSE(have3);
}
