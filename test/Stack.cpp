#include "gtest/gtest.h"


extern "C" {
#include "Stack.h"
}

TEST(Stack, NewStack) {
    // arrange
    Stack *stack = NULL;

    // act
    stack = NewStack();

    // expect
    ASSERT_NE(stack, nullptr);
    EXPECT_EQ(stack->first, nullptr);
}

TEST(Stack, Puch) {
    // arrange
    Stack *stack = NULL;
    stack = NewStack();

    // act
    Puch(stack, 1);

    // expect
    EXPECT_EQ(stack->first->number, 1);
    
    // act
    Puch(stack, 2);

    // expect
    EXPECT_EQ(stack->first->number, 2);
}

TEST(Stack, Pop) {
    // arrange
    int result1 = 0;
    int result2 = 0;
    Stack *stack1 = NULL;
    Stack *stack2 = NULL;
    stack1 = NewStack();
    stack2 = NewStack();
    Puch(stack1, 1);
    Puch(stack1, 5);
    Puch(stack1, 17);
    Puch(stack1, 2);
    Puch(stack1, 4);

    // act
    result1 = Pop(stack1);
    result2 = Pop(stack2);

    // expect
    EXPECT_EQ(result1, 4);
    EXPECT_EQ(result2, STACK_EMPTY);
    
    // act
    result1 = Pop(stack1);

    // expect
    EXPECT_EQ(result1, 2);
}
