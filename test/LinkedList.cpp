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
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);

    // act
    LLAdd(list, node1);
    LLAdd(list, node2);
    LLAdd(list, node3);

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
    LLAdd(list, node1);
    LLAdd(list, node2);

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
    LLAdd(list, node1);
    LLAdd(list, node2);
    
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
    LLAdd(list, node1);
    LLAdd(list, node2);
    LLAdd(list, node3);
    LLAdd(list, node4);

    // act
    LLRemove(list, &node2);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node2, nullptr);
    
    // act
    LLRemove(list, &node4);

    // expect
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(node4, nullptr);
}

TEST(LinkedList, LLRemoveAll) {
    // arrange
    LinkedList *list = NewList();
    LLNode *node1 = NewLLNode(1);
    LLNode *node2 = NewLLNode(2);
    LLNode *node3 = NewLLNode(3);
    LLAdd(list, node1);
    LLAdd(list, node2);
    LLAdd(list, node3);

    // act
    LLRemoveAll(list);

    // expect
    EXPECT_EQ(list->size, 0);
    EXPECT_EQ(list->first, nullptr);
}

TEST(LinkedList, FindLLNode) {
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
    LLAdd(list, node1);
    LLAdd(list, node2);
    LLAdd(list, node3);

    // act
    node1IsHere = FindLLNode(list, node1);
    node2IsHere = FindLLNode(list, node2);
    node3IsHere = FindLLNode(list, node3);
    node4IsHere = FindLLNode(list, node4);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}
