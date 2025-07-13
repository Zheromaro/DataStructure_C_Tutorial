#include "gtest/gtest.h"


extern "C" {
#include "Queue.h"
}

TEST(Queue, NewQueue) {
    // arrange
    Queue *queue = NULL;

    // act
    queue = NewQueue();

    // expect
    ASSERT_NE(queue, nullptr);
    EXPECT_EQ(queue->first, nullptr);
}

TEST(Queue, Enqueue) {
    // arrange
    Queue *queue = NULL;
    queue = NewQueue();

    // act
    Enqueue(queue, 1);

    // expect
    EXPECT_EQ(queue->last->number, 1);
    
    // act
    Enqueue(queue, 2);

    // expect
    EXPECT_EQ(queue->last->number, 1);
}

TEST(Queue, Dequeue) {
    // arrange
    int result1 = 0;
    int result2 = 0;
    Queue *queue1 = NULL;
    Queue *queue2 = NULL;
    queue1 = NewQueue();
    queue2 = NewQueue();
    Enqueue(queue1, 1);
    Enqueue(queue1, 5);
    Enqueue(queue1, 17);
    Enqueue(queue1, 2);
    Enqueue(queue1, 4);

    // act
    result1 = Dequeue(queue1);
    result2 = Dequeue(queue2);

    // expect
    EXPECT_EQ(result1, 1);
    EXPECT_EQ(result2, QUEUE_EMPTY);
    
    // act
    result1 = Dequeue(queue1);

    // expect
    EXPECT_EQ(result1, 5);
}
