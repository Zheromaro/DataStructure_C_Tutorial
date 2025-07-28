#include <gtest/gtest.h>


extern "C" {
#include "Trie.h"
}

struct TrieNode
{
    struct TrieNode *children[256];
    bool terminal;
};

TEST(Trie, TrieAdd) {
    // arrange
    TrieNode *root = nullptr;
    char name1[] = "Zahrawi";
    char name2[] = "Zahro";
    char name3[] = "Zhero";
    char name4[] = "Zahradin";
    char name5[] = "Krimo";
    bool insertSuccessful = true;
    bool insertFail = false;

    // act
    insertSuccessful = TrieAdd(&root, name1);
    insertSuccessful = TrieAdd(&root, name2);
    insertSuccessful = TrieAdd(&root, name3);
    insertSuccessful = TrieAdd(&root, name4);
    insertSuccessful = TrieAdd(&root, name5);
    insertFail = TrieAdd(&root, name5);

    // expect 
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
    EXPECT_NE(root, nullptr);
    EXPECT_NE(root->children['Z'], nullptr);
    EXPECT_FALSE(root->children['Z']->terminal);
    EXPECT_NE(root
        ->children['Z']
        ->children['a']
        ->children['h']
        ->children['r']
        ->children['o']
        , nullptr);
    EXPECT_TRUE(root
        ->children['Z']
        ->children['a']
        ->children['h']
        ->children['r']
        ->children['o']->terminal);
}

TEST(Trie, TrieRemove) {
    // arrange
    TrieNode *root = nullptr;
    char name1[] = "Zahrawi";
    char name2[] = "Zahro";
    char name3[] = "Zhero";
    char name4[] = "Zahradin";
    char name5[] = "Zah";
    char name6[] = "Krimo";
    bool insertSuccessful = true;
    bool insertFail = false;
    TrieAdd(&root, name1);
    TrieAdd(&root, name2);
    TrieAdd(&root, name3);
    TrieAdd(&root, name4);
    TrieAdd(&root, name5);
    TrieAdd(&root, name6);

    // act
    TrieRemove(&root, name3);
    TrieRemove(&root, name5);
    TrieRemove(&root, name6);

    // expect
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
    EXPECT_EQ(root
        ->children['Z']
        ->children['h']
        , nullptr);

    EXPECT_FALSE(root
        ->children['Z']
        ->children['a']
        ->children['h']->terminal);

    EXPECT_EQ(root
        ->children['K']
        , nullptr);
}

TEST(Trie, TrieHas) {
    // arrange
    TrieNode *root = nullptr;
    char name1[] = "Zahrawi";
    char name2[] = "Zahro";
    char name3[] = "Zhero";
    char name4[] = "Zahradin";
    char name5[] = "Zah";
    char name6[] = "Krimo";
    bool isHere1 = true;
    bool isHere2 = true;
    bool isNotHere = false;
    TrieAdd(&root, name1);
    TrieAdd(&root, name2);
    TrieAdd(&root, name3);
    TrieAdd(&root, name4);
    TrieAdd(&root, name5);

    // act
    isHere1 = TrieHas(root, name1);
    isHere2 = TrieHas(root, name1);
    isNotHere = TrieHas(root, name6);

    // expect
    EXPECT_TRUE(isHere1);
    EXPECT_TRUE(isHere2);
    EXPECT_FALSE(isNotHere);
}
