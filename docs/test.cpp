#include <gtest/gtest.h>
#include <gmock/gmock.h>


TEST(widget, ok) { // unit
    int arr[] = {0, 0, 0};
    EXPECT_THAT(arr, ::testing::Contains(5));

    ASSERT_EQ(1,1); // -------- stop unit if test faild
    EXPECT_EQ(1,1); // does not stop unit if test faild
    
    EXPECT_EQ(1,1); // --- equal
    EXPECT_NE(1,1); // not equal
    EXPECT_LT(1,1); // less then
    EXPECT_LE(1,1); // less or equal then
    EXPECT_GT(1,1); // greater then
    EXPECT_GE(1,1); // greater or equal then
    
    EXPECT_STREQ("Zahrawi", "Zahrawi"); // preferred over "EXPECT_EQ" for string
    
}
