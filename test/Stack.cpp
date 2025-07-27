#include "gtest/gtest.h"


extern "C" {
#include "Stack.h"
#include "sharedStruct/LLStructImp.h"
}

void freeIntStack(void *value)
{

}
void printIntStack(void *value)
{
    printf("%d", *(int*)value);
}
bool compareIntStack(void *a, void *b)
{
    return *((int*)a) == *((int*)b);
}
CallbackObj_LL callObjStack = {freeIntStack, printIntStack, compareIntStack};


TEST(Stack, NewStack) {
    // arrange
    Stack *stack = NULL;

    // act
    stack = NewStack(sizeof(int), callObjStack);

    // expect
    ASSERT_NE(stack, nullptr);
    EXPECT_EQ(stack->head, nullptr);
    EXPECT_EQ(stack->length, 0);
    EXPECT_EQ(stack->data_size, sizeof(int));
    EXPECT_EQ(stack->callObj.callbackFree, freeIntStack);
    EXPECT_EQ(stack->callObj.callbackPrint, printIntStack);
    EXPECT_EQ(stack->callObj.callbackCompare, compareIntStack);
}

TEST(Stack, Puch) {
    // arrange
    Stack *stack = NULL;
    stack = NewStack(sizeof(int), callObjStack);
    int values[] = {1, 2};

    // act
    Puch(stack, values);

    // expect
    int *value = (int*)stack->head->data;
    EXPECT_EQ(*value, 1);
    
    // act
    Puch(stack, values+1);

    // expect
    value = (int*)stack->head->data;
    EXPECT_EQ(*value, 2);
}

TEST(Stack, Pop) {
    // arrange
    int *result1 = nullptr;
    int *result2 = nullptr;
    Stack *stack1 = NULL;
    Stack *stack2 = NULL;
    stack1 = NewStack(sizeof(int), callObjStack);
    stack2 = NewStack(sizeof(int), callObjStack);
    int values[] = {1, 5, 17, 2, 4};    
    Puch(stack1, values);
    Puch(stack1, values+1);
    Puch(stack1, values+2);
    Puch(stack1, values+3);
    Puch(stack1, values+4);

    // act
    result1 = (int*)Pop(stack1);
    result2 = (int*)Pop(stack2);

    // expect
    EXPECT_EQ(*result1, 4);
    EXPECT_EQ(result2, nullptr);
    
    // act
    result1 = (int*)Pop(stack1);

    // expect
    EXPECT_EQ(*result1, 2);
}
