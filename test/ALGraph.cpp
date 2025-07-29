#include <gtest/gtest.h>


extern "C" {
#include "ALGraph.h"
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
}

#define NULL_NODE INT32_MIN
typedef struct ALEntry
{
    LinkedList *list;
} ALEntry;
typedef struct ALGraph
{
    unsigned int numNodes;
    ALEntry **elements;
} HashTabel;

TEST(ALGraph, NewALGraph) {
    // arrange
    ALGraph *g = NULL;
    int numNodes = 20;

    // act
    g = NewALGraph(numNodes);

    // expect
    ASSERT_NE(g, nullptr);
    EXPECT_EQ(g->numNodes, numNodes);
    for (int from = 0; from < g->numNodes; from++)
    {
        EXPECT_NE(g->elements[from]->list, nullptr);
    }
}

TEST(ALGraph, FreeALGraph) {
    // arrange
    ALGraph *g = NewALGraph(20);

    // act
    FreeALGraph(&g);

    // expect
    EXPECT_EQ(g, nullptr);
}

TEST(ALGraph, ALGraphInsertEdge) {
    // arrange
    ALGraph *g = NewALGraph(20);
    int to[] = {1, 0, 3, 99};

    // act
    ALGraphInsertEdge(g, 0, 1);
    ALGraphInsertEdge(g, 0, 0);
    ALGraphInsertEdge(g, 5, 3);

    // expect
    EXPECT_TRUE(LLHas(g->elements[0]->list, to));
    EXPECT_TRUE(LLHas(g->elements[0]->list, to+1));
    EXPECT_TRUE(LLHas(g->elements[5]->list, to+2));
    EXPECT_FALSE(LLHas(g->elements[5]->list, to+3));
    EXPECT_FALSE(LLHas(g->elements[2]->list, to));
    
}

TEST(ALGraph, ALGraphRemoveEdge) {
    // arrange
    ALGraph *g = NewALGraph(20);
    int to[] = {1, 0, 3, 99};
    ALGraphInsertEdge(g, 0, 1);
    ALGraphInsertEdge(g, 0, 0);
    ALGraphInsertEdge(g, 5, 3);

    // act
    ALGraphRemoveEdge(g, 0, 1);

    // expect
    EXPECT_TRUE(LLHas(g->elements[0]->list, to+1));
    EXPECT_TRUE(LLHas(g->elements[5]->list, to+2));
    EXPECT_FALSE(LLHas(g->elements[0]->list, to));
    EXPECT_FALSE(LLHas(g->elements[5]->list, to+3));
    EXPECT_FALSE(LLHas(g->elements[2]->list, to));
}

TEST(ALGraph, ALGraphHasEdge) {
    // arrange
    ALGraph *g = NewALGraph(20);
    ALGraphInsertEdge(g, 0, 1);
    ALGraphInsertEdge(g, 0, 0);
    bool have1 = true;
    bool have2 = true;
    bool have3 = true;

    // act
    have1 = ALGraphHasEdge(g, 0, 0);
    have2 = ALGraphHasEdge(g, 0, 1);
    have3 = ALGraphHasEdge(g, 1, 2);

    // expect
    EXPECT_TRUE(have1);
    EXPECT_TRUE(have2);
    EXPECT_FALSE(have3);
}
