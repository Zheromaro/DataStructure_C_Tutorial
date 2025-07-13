#include "gtest/gtest.h"


extern "C" {
#include "LinkedList.h"
}

TEST(LinkedList, NewList) {
    // arrange
    LinkedList *list = NULL;

    // act
    list = NewList();

    // expect
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->first, nullptr);
    EXPECT_EQ(list->size, 0);
}

TEST(LinkedList, NewLLNode) {
    // arrange
    LLNode *node = NULL;
    int value = 1;

    // act
    node = NewLLNode(value);

    // expect
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->next, nullptr);
    EXPECT_EQ(node->number, value);
}

TEST(LinkedList, LLAdd) {
    // arrange
    LinkedList *list = NewList();

    // act
    LLAdd(list, 1);
    LLAdd(list, 2);
    LLAdd(list, 3);

    // expect
    LLNode *node1 = LLFindNode(list, 1);
    LLNode *node2 = LLFindNode(list, 2);
    LLNode *node3 = LLFindNode(list, 3);
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
}

TEST(LinkedList, LLAddNode) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);

    // act
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
}

TEST(LinkedList, LLAddBefore) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLNode *node4 = NewLLNode(4);
    LLAddNode(list, node1);
    LLAddNode(list, node2);

    // act
    LLAddBefore(list, node2, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(node3->next, node2);

    // act
    LLAddBefore(list, node2, node4);

    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(node3->next, node4);
    EXPECT_EQ(node4->next, node2);
}

TEST(LinkedList, LLAddAfter) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLNode *node4 = NewLLNode(4);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    
    // act
    LLAddAfter(list, node2, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(node2->next, node3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLAddAfter(list, node1, node4);
    
    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(node1->next, node4);
    EXPECT_EQ(node4->next, nullptr);
}

TEST(LinkedList, LLRemove) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLNode *node4 = NewLLNode(4);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);
    LLAddNode(list, node4);

    // act
    LLRemove(list, 2);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLRemove(list, 4);

    // expect
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(list->first, node3);
}

TEST(LinkedList, LLRemoveNode) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLNode *node4 = NewLLNode(4);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);
    LLAddNode(list, node4);

    // act
    LLRemoveNode(list, node2);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLRemoveNode(list, node4);

    // expect
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(list->first, node3);
}

TEST(LinkedList, LLRemoveAll) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // act
    LLRemoveAll(list);

    // expect
    EXPECT_EQ(list->size, 0);
    EXPECT_EQ(list->first, nullptr);
}

TEST(LinkedList, LLHasNode) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLNode *node4 = NewLLNode(4);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // act
    node1IsHere = LLHasNode(list, node1);
    node2IsHere = LLHasNode(list, node2);
    node3IsHere = LLHasNode(list, node3);
    node4IsHere = LLHasNode(list, node4);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}

TEST(LinkedList, LLFindNode) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1IsHere = nullptr;
    LLNode *node2IsHere = nullptr;
    LLNode *node3IsHere = nullptr;
    LLNode *node4IsHere = nullptr;
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // act
    node1IsHere = LLFindNode(list, 1);
    node2IsHere = LLFindNode(list, 2);
    node3IsHere = LLFindNode(list, 3);
    node4IsHere = LLFindNode(list, 4);

    // expect
    EXPECT_EQ(node1IsHere, node1);
    EXPECT_EQ(node2IsHere, node2);
    EXPECT_EQ(node3IsHere, node3);
    EXPECT_EQ(node4IsHere, nullptr);
}
