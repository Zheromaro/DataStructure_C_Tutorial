#include "gtest/gtest.h"


extern "C" {
#include "DoubleLinkedList.h"
}

TEST(DoubleLinkedList, NewDList) {
    // arrange
    DLinkedList *list = NULL;

    // act
    list = NewDList();

    // expect
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->first, nullptr);
    EXPECT_EQ(list->last, nullptr);
    EXPECT_EQ(list->size, 0);
}

TEST(DoubleLinkedList, NewDLLNode) {
    // arrange
    DLLNode *node = NULL;
    int value = 1;

    // act
    node = NewDLLNode(value);

    // expect
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->next, nullptr);
    EXPECT_EQ(node->previous, nullptr);
    EXPECT_EQ(node->number, value);
}

TEST(DoubleLinkedList, DLLAdd) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);

    // act
    DLLAdd(list, node1);
    DLLAdd(list, node2);
    DLLAdd(list, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(list->last, node1);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
    EXPECT_EQ(node1->previous, node2);
    EXPECT_EQ(node2->previous, node3);
    EXPECT_EQ(node3->previous, nullptr);
}

TEST(DoubleLinkedList, DLLAddBefore) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLNode *node4 = NewDLLNode(4);
    DLLAdd(list, node1);
    DLLAdd(list, node2);

    // act
    DLLAddBefore(list, node2, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(list->last, node1);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node3->previous, nullptr);
    EXPECT_EQ(node2->previous, node3);

    // act
    DLLAddBefore(list, node2, node4);

    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(list->first, node3);
    EXPECT_EQ(list->last, node1);
    EXPECT_EQ(node3->next, node4);
    EXPECT_EQ(node4->next, node2);
    EXPECT_EQ(node4->previous, node3);
    EXPECT_EQ(node2->previous, node4);
}

TEST(DoubleLinkedList, DLLAddAfter) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLNode *node4 = NewDLLNode(4);
    DLLAdd(list, node1);
    DLLAdd(list, node2);
    
    // act
    DLLAddAfter(list, node2, node3);

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->last, node1);
    EXPECT_EQ(list->first, node2);
    EXPECT_EQ(node2->next, node3);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node3->previous, node2);
    EXPECT_EQ(node1->previous, node3);
    
    // act
    DLLAddAfter(list, node1, node4);
    
    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(list->last, node4);
    EXPECT_EQ(list->first, node2);
    EXPECT_EQ(node1->next, node4);
    EXPECT_EQ(node4->next, nullptr);
    EXPECT_EQ(node4->previous, node1);
}

TEST(DoubleLinkedList, DLLRemove) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLNode *node4 = NewDLLNode(4);
    DLLNode *node5 = NewDLLNode(5);
    DLLAdd(list, node1);
    DLLAdd(list, node2);
    DLLAdd(list, node3);
    DLLAdd(list, node4);
    DLLAdd(list, node5);

    // act
    DLLRemove(list, &node2); // remove middle

    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node1->previous, node3);
    EXPECT_EQ(node2, nullptr);

    // act
    DLLRemove(list, &node5); // remove first

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node4);
    EXPECT_EQ(node4->previous, nullptr);
    EXPECT_EQ(node5, nullptr);

    // act
    DLLRemove(list, &node1); // remove last

    // expect
    EXPECT_EQ(list->last, node3);
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(node3->next, nullptr);
    EXPECT_EQ(node1, nullptr);
}

TEST(DoubleLinkedList, DLLRemoveAll) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLAdd(list, node1);
    DLLAdd(list, node2);
    DLLAdd(list, node3);

    // act
    DLLRemoveAll(list);

    // expect
    EXPECT_EQ(list->size, 0);
    EXPECT_EQ(list->first, nullptr);
    EXPECT_EQ(list->last, nullptr);
}

TEST(DoubleLinkedList, FindDLLNode) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLNode *node4 = NewDLLNode(4);
    DLLAdd(list, node1);
    DLLAdd(list, node2);
    DLLAdd(list, node3);

    // act
    node1IsHere = FindDLLNode(list, node1);
    node2IsHere = FindDLLNode(list, node2);
    node3IsHere = FindDLLNode(list, node3);
    node4IsHere = FindDLLNode(list, node4);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}
