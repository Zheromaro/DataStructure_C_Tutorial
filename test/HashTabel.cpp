#include <gtest/gtest.h>
#include <gmock/gmock.h>


extern "C" {
#include "HashTabel.h"
}

class HashTabel : public ::testing::Test
{
protected:
    // is available in all TEST_F
    Element table[20];
    int size = 20; 
    
    // called before every TEST_F
    void SetUp() override {
        InitHashTable(table, size);
    }
    
    // called after every TEST_F
    void TearDown() override {
        
    }
};

TEST(HashTabelBase, Hash) {
    // arrange
    char name[] = "Zahro";
    int value1 = 0;
    int value2 = 0;
    int size = 20;

    // act
    value1 = Hash(name, size);
    value2 = Hash(name, size);

    // expect
    EXPECT_LE(value1, size);
    EXPECT_LE(value2, size);
    EXPECT_EQ(value1, value2);
}

TEST(HashTabelBase, InitHashTable) {
    // arrange
    Element table[20];
    int size = 20;

    // act
    InitHashTable(table, size);

    // expect
    bool isZero = true;
    bool isNull = true;
    for (int i = 0; i < size; i++)
    {
        if (table[i].value != 0) isZero = false;
        if (table[i].list != NULL) isNull = false;
    }

    EXPECT_TRUE(isZero);
    EXPECT_TRUE(isNull);
}

TEST_F(HashTabel, HTInsert)
{
    // arrange
    char name[] = "Zahrawi";
    int value = 2;

    // act
    HTInsert(name, value, table, size);

    // expect
    bool isZero = true;
    for (int i = 0; i < size; i++)
    {
        if (table[i].value != 0) isZero = false;
    }

    EXPECT_FALSE(isZero);
}

TEST_F(HashTabel, HTFind)
{
    // arrange
    char name[] = "Zahrawi";
    int value = 2;
    HTInsert(name, value, table, size);
    Element *serchedElement = nullptr;

    // act
    serchedElement = HTFind(name, table, size);

    // expect
    EXPECT_EQ(serchedElement->value, value);
}

TEST_F(HashTabel, HTDelete)
{
    // arrange
    char name[] = "Zahrawi";
    int value = 2;
    HTInsert(name, value, table, size);
    Element *deletedElement = HTFind(name, table, size);

    // act
    HTDelete(name, table, size);

    // expect
    EXPECT_EQ(deletedElement->value, 0);
}
