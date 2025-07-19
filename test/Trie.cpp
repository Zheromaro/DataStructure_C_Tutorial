#include <gtest/gtest.h>


extern "C" {
#include "Trie.h"
}

struct TrieNode
{
    struct TrieNode *children[256];
    bool terminal;
};

TEST(Trie, TrieInsertNode) {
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
    insertSuccessful = TrieInsertNode(&root, name1);
    insertSuccessful = TrieInsertNode(&root, name2);
    insertSuccessful = TrieInsertNode(&root, name3);
    insertSuccessful = TrieInsertNode(&root, name4);
    insertSuccessful = TrieInsertNode(&root, name5);
    insertFail = TrieInsertNode(&root, name5);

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

TEST(Trie, TrieDeleteNode) {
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
    TrieInsertNode(&root, name1);
    TrieInsertNode(&root, name2);
    TrieInsertNode(&root, name3);
    TrieInsertNode(&root, name4);
    TrieInsertNode(&root, name5);
    TrieInsertNode(&root, name6);

    // act
    TrieDeleteNode(&root, name3);
    TrieDeleteNode(&root, name5);
    TrieDeleteNode(&root, name6);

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

TEST(Trie, TrieHasNode) {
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
    TrieInsertNode(&root, name1);
    TrieInsertNode(&root, name2);
    TrieInsertNode(&root, name3);
    TrieInsertNode(&root, name4);
    TrieInsertNode(&root, name5);

    // act
    isHere1 = TrieHasNode(root, name1);
    isHere2 = TrieHasNode(root, name1);
    isNotHere = TrieHasNode(root, name6);

    // expect
    EXPECT_TRUE(isHere1);
    EXPECT_TRUE(isHere2);
    EXPECT_FALSE(isNotHere);
}
