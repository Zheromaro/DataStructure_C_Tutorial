#include "gtest/gtest.h"


extern "C" {
#include "LinkedList.h"
#include "sharedStruct/LLStructImp.h"
}

void freeInt(void *value)
{

}
void printInt(void *value)
{
    printf("%d", *(int*)value);
}
bool compareInt(void *a, void *b)
{
    return *((int*)a) == *((int*)b);
}

CallbackObj_LL callObj = {freeInt, printInt, compareInt};
CallbackObj_LL callObj2 = {freeInt, printInt, NULL};

TEST(LinkedList, NewLL) {
    // arrange
    LinkedList *list = NULL;

    // act
    list = NewLL(sizeof(int), callObj);

    // expect
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->head, nullptr);
    EXPECT_EQ(list->length, 0);
    EXPECT_EQ(list->data_size, sizeof(int));
    EXPECT_EQ(list->callObj.callbackFree, freeInt);
    EXPECT_EQ(list->callObj.callbackPrint, printInt);
    EXPECT_EQ(list->callObj.callbackCompare, compareInt);
}

TEST(LinkedList, FreeLL) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    // act
    FreeLL(&list);

    // expect
    EXPECT_EQ(list, nullptr);
}

TEST(LinkedList, NewLLNode) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);
    LinkedList *list2 = NewLL(sizeof(int), callObj2);

    LLNode *node = NULL;
    LLNode *node2 = NULL;
    int value[] = {1};

    // act
    node = NewLLNode(list, value);
    node2 = NewLLNode(list2, value);

    // expect
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->next, nullptr);
    EXPECT_EQ(*((int*)node->data), *value);

    ASSERT_NE(node2, nullptr);
    EXPECT_EQ(node2->next, nullptr);
    EXPECT_EQ(node2->data, value);
}

TEST(LinkedList, LLAdd) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3};

    // act
    for (int i = 0; i < 3; i++)
    {
        LLAdd(list, values+i);
    }
    

    // expect
    LLNode *node1 = list->head->next->next;
    LLNode *node2 = list->head->next;
    LLNode *node3 = list->head;
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
}

TEST(LinkedList, LLAddNode) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);

    // act
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(node3->next, node2);
    EXPECT_EQ(node2->next, node1);
    EXPECT_EQ(node1->next, nullptr);
}

TEST(LinkedList, LLAddBefore) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);

    // act
    LLAddBefore(list, node2, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(list->head, node3);
    EXPECT_EQ(node3->next, node2);

    // act
    LLAddBefore(list, node2, node4);

    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(node3->next, node4);
    EXPECT_EQ(node4->next, node2);
}

TEST(LinkedList, LLAddAfter) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    
    // act
    LLAddAfter(list, node2, node3);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(node2->next, node3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLAddAfter(list, node1, node4);
    
    // expect
    EXPECT_EQ(list->length, 4);
    EXPECT_EQ(node1->next, node4);
    EXPECT_EQ(node4->next, nullptr);
}

TEST(LinkedList, LLRemove) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);
    LLAddNode(list, node4);

    // act
    LLRemove(list, values+1);  // remove middle

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLRemove(list, values+3);  // remove head

    // expect
    EXPECT_EQ(list->length, 2);
    EXPECT_EQ(list->head, node3);
}

TEST(LinkedList, LLRemoveNode) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);
    LLAddNode(list, node4);

    // act
    LLRemoveNode(list, node2);

    // expect
    EXPECT_EQ(list->length, 3);
    EXPECT_EQ(node3->next, node1);
    
    // act
    LLRemoveNode(list, node4);

    // expect
    EXPECT_EQ(list->length, 2);
    EXPECT_EQ(list->head, node3);
}

TEST(LinkedList, LLRemoveAll) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // act
    LLRemoveAll(list);

    // expect
    EXPECT_EQ(list->length, 0);
    EXPECT_EQ(list->head, nullptr);
}

TEST(LinkedList, LLHas) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAddNode(list, node3);

    // act
    node1IsHere = LLHas(list, values);
    node2IsHere = LLHas(list, values+1);
    node3IsHere = LLHas(list, values+2);
    node4IsHere = LLHas(list, values+3);

    // expect
    EXPECT_TRUE(node1IsHere);
    EXPECT_TRUE(node2IsHere);
    EXPECT_TRUE(node3IsHere);
    EXPECT_FALSE(node4IsHere);
}

TEST(LinkedList, LLHasNode) {
    // arrange
    bool node1IsHere = false;
    bool node2IsHere = false;
    bool node3IsHere = false;
    bool node4IsHere = false;
    LinkedList *list = NewLL(sizeof(int), callObj);

    int values[] = {1, 2, 3, 4};
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLNode *node3 = NewLLNode(list, values+2);
    LLNode *node4 = NewLLNode(list, values+3);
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
    // with the Compare CallBack
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);
    LLNode *node1Fonud = nullptr;
    LLNode *node2Fonud = nullptr;
    LLNode *node3Fonud = nullptr;
    LLNode *node4Fonud = nullptr;
    int values[] = {1, 2, 3};
    LLAdd(list, values);
    LLAdd(list, values+1);
    LLAdd(list, values+2);

    // act
    node1Fonud = LLFindNode(list, values);
    node2Fonud = LLFindNode(list, values+1);
    node3Fonud = LLFindNode(list, values+2);
    node4Fonud = LLFindNode(list, values+3);

    // expect
    EXPECT_EQ( *((int*)node1Fonud->data), *(values));
    EXPECT_EQ( *((int*)node2Fonud->data), *(values+1));
    EXPECT_EQ( *((int*)node3Fonud->data), *(values+2));
    EXPECT_EQ(node4Fonud, nullptr);

    // without the Compare CallBack
    // arrange
    LinkedList *list2 = NewLL(sizeof(int), callObj2);
    LLAdd(list2, values);
    LLAdd(list2, values+1);
    LLAdd(list2, values+2);

    // act
    node1Fonud = LLFindNode(list2, values);
    node2Fonud = LLFindNode(list2, values+1);
    node3Fonud = LLFindNode(list2, values+2);
    node4Fonud = LLFindNode(list2, values+3);

    // expect
    EXPECT_EQ(node1Fonud->data, values);
    EXPECT_EQ(node2Fonud->data, values+1);
    EXPECT_EQ(node3Fonud->data, values+2);
    EXPECT_EQ(node4Fonud, nullptr);
}

TEST(LinkedList, DLLGetSize) {
    // arrange
    LinkedList *list = NewLL(sizeof(int), callObj);
    int size = 0;
    int values[] = {1, 2, 3, 4}; 
    LLNode *node1 = NewLLNode(list, values);
    LLNode *node2 = NewLLNode(list, values+1);
    LLAddNode(list, node1);
    LLAddNode(list, node2);
    LLAdd(list, values+2);
    LLAdd(list, values+3);

    // act
    size = LLGetSize(list);

    // expect
    EXPECT_EQ(size, list->length);
    EXPECT_EQ(size, 4);
}
