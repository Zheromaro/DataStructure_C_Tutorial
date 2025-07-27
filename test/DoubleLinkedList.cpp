#include "gtest/gtest.h"


extern "C" {
#include "DoubleLinkedList.h"
#include "sharedStruct/DLLStructImp.h"
}

void freeIntDLL(void *value)
{

}
void printIntDLL(void *value)
{
    printf("%d", *(int*)value);
}
bool compareIntDLL(void *a, void *b)
{
    return *(int*)a == *(int*)b;
}

CallbackObj_LL callObjDLL = {freeIntDLL, printIntDLL, compareIntDLL};
CallbackObj_LL callObjDLL2 = {freeIntDLL, printIntDLL, NULL};


TEST(DoubleLinkedList, NewDLL) {
    // arrange
    DLinkedList *list = NULL;

    // act
    list = NewDLL(sizeof(int), callObjDLL);

    // expect
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
    EXPECT_EQ(list->length, 0);
    EXPECT_EQ(list->callObj.callbackFree, freeIntDLL);
    EXPECT_EQ(list->callObj.callbackPrint, printIntDLL);
    EXPECT_EQ(list->callObj.callbackCompare, compareIntDLL);
}

TEST(DoubleLinkedList, FreeDLL) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);

    // act
    FreeDLL(&list);

    // expect
    EXPECT_EQ(list, nullptr);
}

TEST(DoubleLinkedList, NewDLLNode) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    DLinkedList *list2 = NewDLL(sizeof(int), callObjDLL2);

    DLLNode *node = NULL;
    DLLNode *node2 = NULL;
    int value[] = {1};

    // act
    node = NewDLLNode(list, value);
    node2 = NewDLLNode(list2, value);

    // expect
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->next, nullptr);
    EXPECT_EQ(node->previous, nullptr);
    EXPECT_EQ(*((int*)node->data), *value);

    ASSERT_NE(node2, nullptr);
    EXPECT_EQ(node2->next, nullptr);
    EXPECT_EQ(node->previous, nullptr);
    EXPECT_EQ(node2->data, value);
}

TEST(DoubleLinkedList, DLLAdd) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3}; 
    // act
    DLLAdd(list, values);
    DLLAdd(list, values+1);
    DLLAdd(list, values+2);
    
    // expect
    DLLNode *node1 = list->head->next->next;
    DLLNode *node2 = list->head->next;
    DLLNode *node3 = list->head;
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(list->tail, node1);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
    EXPECT_EQ(node1->previous, node2);
    EXPECT_EQ(node2->previous, node3);
    EXPECT_EQ(node3->previous, nullptr);
}

TEST(DoubleLinkedList, DLLAddNode) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);

    // act
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(list->tail, node1);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
    EXPECT_EQ(node1->previous, node2);
    EXPECT_EQ(node2->previous, node3);
    EXPECT_EQ(node3->previous, nullptr);
}

TEST(DoubleLinkedList, DLLAddBefore) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3, 4}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);

    // act
    DLLAddBefore(list, node2, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(list->tail, node1);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node3->previous, nullptr);
    EXPECT_EQ(node2->previous, node3);

    // act
    DLLAddBefore(list, node2, node4);

    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(list->tail, node1);
    EXPECT_EQ(node3->next, node4);
    EXPECT_EQ(node4->next, node2);
    EXPECT_EQ(node4->previous, node3);
    EXPECT_EQ(node2->previous, node4);
}

TEST(DoubleLinkedList, DLLAddAfter) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3, 4}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    
    // act
    DLLAddAfter(list, node2, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->tail, node1);
    EXPECT_EQ(list->head, node2);
    EXPECT_EQ(node2->next, node3);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node3->previous, node2);
    EXPECT_EQ(node1->previous, node3);
    
    // act
    DLLAddAfter(list, node1, node4);
    
    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(list->tail, node4);
    EXPECT_EQ(list->head, node2);
    EXPECT_EQ(node1->next, node4);
    EXPECT_EQ(node4->next, nullptr);
    EXPECT_EQ(node4->previous, node1);
}

TEST(DoubleLinkedList, DLLRemove) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3, 4, 5}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
    DLLNode *node5 = NewDLLNode(list, values+4);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);
    DLLAddNode(list, node4);
    DLLAddNode(list, node5);

    
    // act
    DLLRemove(list, values+1); // remove middle

    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node1->previous, node3);    

    // act
    DLLRemove(list, values+4);  // remove first

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node4);
    EXPECT_EQ(node4->previous, nullptr);

    // act
    DLLRemove(list, values); // remove last

    // expect
    EXPECT_EQ(list->tail, node3);
    EXPECT_EQ(list->length, 2);
    EXPECT_EQ(node3->next, nullptr);
}

TEST(DoubleLinkedList, DLLRemoveNode) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3, 4, 5}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
    DLLNode *node5 = NewDLLNode(list, values+4);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);
    DLLAddNode(list, node4);
    DLLAddNode(list, node5);

    // act
    DLLRemoveNode(list, node2); // remove middle

    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(node3->next, node1);
    EXPECT_EQ(node1->previous, node3);

    // act
    DLLRemoveNode(list, list->head); 

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node4);
    EXPECT_EQ(node4->previous, nullptr);

    // act
    DLLRemoveNode(list, list->tail);

    // expect
    EXPECT_EQ(list->tail, node3);
    EXPECT_EQ(list->length, 2);
    EXPECT_EQ(node3->next, nullptr);
}

TEST(DoubleLinkedList, DLLRemoveAll) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

    // act
    DLLRemoveAll(list);

    // expect
    EXPECT_EQ(list->length, 0);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->tail, nullptr);
}

TEST(DoubleLinkedList, DLLHas) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    
    int values[] = {1, 2, 3, 4}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAddNode(list, node3);

    // act
    node1IsHere = DLLHas(list, values);
    node2IsHere = DLLHas(list, values+1);
    node3IsHere = DLLHas(list, values+2);
    node4IsHere = DLLHas(list, values+3);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}

TEST(DoubleLinkedList, DLLHasNode) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int values[] = {1, 2, 3, 4}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLNode *node3 = NewDLLNode(list, values+2);
    DLLNode *node4 = NewDLLNode(list, values+3);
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
    // with the Compare CallBack
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    DLLNode *node1Found = nullptr;
    DLLNode *node2Found = nullptr;
    DLLNode *node3Found = nullptr;
    DLLNode *node4Found = nullptr;
    int values[] = {1, 2, 3, 4}; 
    DLLAdd(list, values);
    DLLAdd(list, values+1);
    DLLAdd(list, values+2);

    // act
    node1Found = DLLFindNode(list, values);
    node2Found = DLLFindNode(list, values+1);
    node3Found = DLLFindNode(list, values+2);
    node4Found = DLLFindNode(list, values+3);

    // expect
    EXPECT_EQ( *((int*)node1Found->data), *(values));
    EXPECT_EQ( *((int*)node2Found->data), *(values+1));
    EXPECT_EQ( *((int*)node3Found->data), *(values+2));
    EXPECT_EQ(node4Found, nullptr);

    // without the Compare CallBack
    // arrange
    DLinkedList *list2 = NewDLL(sizeof(int), callObjDLL2);
    DLLAdd(list2, values);
    DLLAdd(list2, values+1);
    DLLAdd(list2, values+2);

    // act
    node1Found = DLLFindNode(list2, values);
    node2Found = DLLFindNode(list2, values+1);
    node3Found = DLLFindNode(list2, values+2);
    node4Found = DLLFindNode(list2, values+3);

    // expect
    EXPECT_EQ(node1Found->data, values);
    EXPECT_EQ(node2Found->data, values+1);
    EXPECT_EQ(node3Found->data, values+2);
    EXPECT_EQ(node4Found, nullptr);
}

TEST(DoubleLinkedList, DLLGetSize) {
    // arrange
    DLinkedList *list = NewDLL(sizeof(int), callObjDLL);
    int size = 0;
    int values[] = {1, 2, 3, 4}; 
    DLLNode *node1 = NewDLLNode(list, values);
    DLLNode *node2 = NewDLLNode(list, values+1);
    DLLAddNode(list, node1);
    DLLAddNode(list, node2);
    DLLAdd(list, values+2);
    DLLAdd(list, values+3);

    // act
    size = DLLGetSize(list);

    // expect
    EXPECT_EQ(size, list->length);
    EXPECT_EQ(size, 4);
}
