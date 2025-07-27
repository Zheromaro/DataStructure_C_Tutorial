#include "gtest/gtest.h"


extern "C" {
#include "Queue.h"
#include "sharedStruct/DLLStructImp.h"
}

void freeIntQueue(void *value)
{

}
void printIntQueue(void *value)
{
    printf("%d", *(int*)value);
}
bool compareIntQueue(void *a, void *b)
{
    return *((int*)a) == *((int*)b);
}

CallbackObj_LL callObjQueue = {freeIntQueue, printIntQueue, compareIntQueue};


TEST(Queue, NewQueue) {
    // arrange
    Queue *queue = NULL;

    // act
    queue = NewQueue(sizeof(int), callObjQueue);

    // expect
    ASSERT_NE(queue, nullptr);
    EXPECT_EQ(queue->head, nullptr);
    EXPECT_EQ(queue->length, 0);
    EXPECT_EQ(queue->data_size, sizeof(int));
    EXPECT_EQ(queue->callObj.callbackFree, freeIntQueue);
    EXPECT_EQ(queue->callObj.callbackPrint, printIntQueue);
    EXPECT_EQ(queue->callObj.callbackCompare, compareIntQueue);
}

TEST(Queue, Enqueue) {
    // arrange
    Queue *queue = nullptr;
    queue = NewQueue(sizeof(int), callObjQueue);
    int values[] = {1, 2};

    // act
    Enqueue(queue, values);

    // expect
    int *value = (int*)queue->tail->data;
    EXPECT_EQ(*value, 1);
    
    // act
    Enqueue(queue, values+1);

    // expect
    value = (int*)queue->tail->data;
    EXPECT_EQ(*value, 1);
}

TEST(Queue, Dequeue) {
    // arrange
    int *result1 = 0;
    int *result2 = 0;
    Queue *queue1 = nullptr;
    Queue *queue2 = nullptr;
    queue1 = NewQueue(sizeof(int), callObjQueue);
    queue2 = NewQueue(sizeof(int), callObjQueue);
    int values[] = {1, 5, 17, 2, 4};
    Enqueue(queue1, values);
    Enqueue(queue1, values+1);
    Enqueue(queue1, values+2);
    Enqueue(queue1, values+3);
    Enqueue(queue1, values+4);

    // act
    result1 = (int*)Dequeue(queue1);
    result2 = (int*)Dequeue(queue2);

    // expect
    EXPECT_EQ(*result1, 1);
    EXPECT_EQ(result2, nullptr);
    
    // act
    result1 = (int*)Dequeue(queue1);

    // expect
    EXPECT_EQ(*result1, 5);
}
