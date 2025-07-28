#include "gtest/gtest.h"


extern "C" {
#include "BinaryTree.h"
}

struct BTreeNode
{
    int value;
    BTreeNode *left;
    BTreeNode *right;
};

TEST(BinaryTree, BSTreeAdd) {
    // arrange
    BTreeNode *root = nullptr;
    bool insertSuccessful = true;

    // act
    insertSuccessful = BSTreeAdd(&root, 77);
    insertSuccessful = BSTreeAdd(&root, 19);
    insertSuccessful = BSTreeAdd(&root, 22);
    insertSuccessful = BSTreeAdd(&root, 106);
    insertSuccessful = BSTreeAdd(&root, 444);
    insertSuccessful = BSTreeAdd(&root, -568);
    insertSuccessful = BSTreeAdd(&root, -66);

    // expect    
    EXPECT_TRUE(insertSuccessful);
    EXPECT_EQ(root->value, 77);
    EXPECT_EQ(root->left->value, 19);
    EXPECT_EQ(root->left->right->value, 22);
    EXPECT_EQ(root->right->value, 106);
    EXPECT_EQ(root->right->right->value, 444);
    EXPECT_EQ(root->left->left->value, -568);
    EXPECT_EQ(root->left->left->right->value, -66);
}

TEST(BinaryTree, BSTreeRemove) {
    // arrange
    BTreeNode *root = nullptr;
    BSTreeAdd(&root, 77);
    BSTreeAdd(&root, 19);
    BSTreeAdd(&root, 22);
    BSTreeAdd(&root, 106);
    BSTreeAdd(&root, 99);
    BSTreeAdd(&root, 80);
    BSTreeAdd(&root, 444);
    BSTreeAdd(&root, -568);
    BSTreeAdd(&root, -66);

    // act
    BSTreeRemove(&root, 77);
    BSTreeRemove(&root, -568);
    BSTreeRemove(&root, 22);


    // expect    
    EXPECT_EQ(root->value, 80);
    EXPECT_EQ(root->right->left->left, nullptr);
    EXPECT_EQ(root->left->left->value, -66);
    EXPECT_EQ(root->left->left->right, nullptr);
    EXPECT_EQ(root->left->right, nullptr); // node 22 soulde be deleted
}

TEST(BinaryTree, BSTreeHas) {
    // arrange
    BTreeNode *root = nullptr;
    bool insertSuccessful = true;
    bool insertFail = false;
    BSTreeAdd(&root, 77);
    BSTreeAdd(&root, 19);
    BSTreeAdd(&root, 22);
    BSTreeAdd(&root, 106);
    BSTreeAdd(&root, 444);
    BSTreeAdd(&root, -568);
    BSTreeAdd(&root, -66);

    // act
    insertSuccessful = BSTreeHas(root, 77);
    insertSuccessful = BSTreeHas(root, 19);
    insertSuccessful = BSTreeHas(root, 444);
    insertFail = BSTreeHas(root, 4);
    insertFail = BSTreeHas(root, 999);

    // expect    
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
}

TEST(BinaryTree, BSTreeDepth) {
    // arrange
    BTreeNode *root = nullptr;
    int depth = 0;
    BSTreeAdd(&root, 77);
    BSTreeAdd(&root, 19);
    BSTreeAdd(&root, 22);
    BSTreeAdd(&root, 106);
    BSTreeAdd(&root, 444);
    BSTreeAdd(&root, -568);
    BSTreeAdd(&root, -66);
    BSTreeAdd(&root, -900);

    // act
    depth = BSTreeDepth(root);

    // expect    
    EXPECT_EQ(depth, 4);
}
