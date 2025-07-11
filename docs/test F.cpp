#include "gtest/gtest.h"
#include <iostream>


class HashTabel : public ::testing::Test
{
protected:
    int a = 0; // is available in all TEST_F

    // called before every TEST_F
    void SetUp() override {

    }

    // called after every TEST_F
    void TearDown() override {

    }
};

TEST_F(HashTabel, test1)
{
    // ---testing--- 
}

TEST_F(HashTabel, test2)
{
    // ---testing--- 
}

TEST_F(HashTabel, test3)
{
    // ---testing--- 
}
