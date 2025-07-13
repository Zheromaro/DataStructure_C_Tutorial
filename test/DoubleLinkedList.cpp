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
    
    // act
    DLLAdd(list, 1);
    DLLAdd(list, 2);
    DLLAdd(list, 3);
    
    // expect
    DLLNode *node1 = DLLFindNode(list, 1);
    DLLNode *node2 = DLLFindNode(list, 2);
    DLLNode *node3 = DLLFindNode(list, 3);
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

TEST(DoubleLinkedList, DLLAddNode) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);

    // act
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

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
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);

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
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    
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
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);
    DLLAddNode(list, node4);
    DLLAddNode(list, node5);

    // act
    DLLRemove(list, 2); // remove middle

    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node1->previous, node3);

    // act
    DLLRemove(list, 5);  // remove first

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node4);
    EXPECT_EQ(node4->previous, nullptr);

    // act
    DLLRemove(list, 1); // remove last

    // expect
    EXPECT_EQ(list->last, node3);
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(node3->next, nullptr);
}

TEST(DoubleLinkedList, DLLRemoveNode) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLNode *node4 = NewDLLNode(4);
    DLLNode *node5 = NewDLLNode(5);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);
    DLLAddNode(list, node4);
    DLLAddNode(list, node5);

    // act
    DLLRemoveNode(list, node2); // remove middle

    // expect
    EXPECT_EQ(list->size, 4);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node1->previous, node3);

    // act
    DLLRemoveNode(list, list->first); 

    // expect
    EXPECT_EQ(list->size, 3);
    EXPECT_EQ(list->first, node4);
    EXPECT_EQ(node4->previous, nullptr);

    // act
    DLLRemoveNode(list, list->last);

    // expect
    EXPECT_EQ(list->last, node3);
    EXPECT_EQ(list->size, 2);
    EXPECT_EQ(node3->next, nullptr);
}

TEST(DoubleLinkedList, DLLRemoveAll) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1 = NewDLLNode(1);
    DLLNode *node2 = NewDLLNode(2);
    DLLNode *node3 = NewDLLNode(3);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

    // act
    DLLRemoveAll(list);

    // expect
    EXPECT_EQ(list->size, 0);
    EXPECT_EQ(list->first, nullptr);
    EXPECT_EQ(list->last, nullptr);
}

TEST(DoubleLinkedList, DLLHasNode) {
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
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

    // act
    node1IsHere = DLLHasNode(list, node1);
    node2IsHere = DLLHasNode(list, node2);
    node3IsHere = DLLHasNode(list, node3);
    node4IsHere = DLLHasNode(list, node4);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}

TEST(DoubleLinkedList, DLLFindNode) {
    // arrange
    DLinkedList *list = NewDList();
    DLLNode *node1Found = NewDLLNode(1);
    DLLNode *node2Found = NewDLLNode(2);
    DLLNode *node3Found = NewDLLNode(3);
    DLLNode *node4Found = NewDLLNode(4);
    DLLAdd(list, 1);
    DLLAdd(list, 2);
    DLLAdd(list, 3);

    // act
    node1Found = DLLFindNode(list, 1);
    node2Found = DLLFindNode(list, 2);
    node3Found = DLLFindNode(list, 3);
    node4Found = DLLFindNode(list, 4);

    // expect
    EXPECT_EQ(node1Found->number, 1);
    EXPECT_EQ(node2Found->number, 2);
    EXPECT_EQ(node3Found->number, 3);
    EXPECT_EQ(node4Found, nullptr);
}
