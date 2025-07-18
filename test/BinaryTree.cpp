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

TEST(BinaryTree, BTreeInsert) {
    // arrange
    BTreeNode *root = nullptr;
    bool insertSuccessful = true;

    // act
    insertSuccessful = BTreeInsert(&root, 77);
    insertSuccessful = BTreeInsert(&root, 19);
    insertSuccessful = BTreeInsert(&root, 22);
    insertSuccessful = BTreeInsert(&root, 106);
    insertSuccessful = BTreeInsert(&root, 444);
    insertSuccessful = BTreeInsert(&root, -568);
    insertSuccessful = BTreeInsert(&root, -66);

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

TEST(BinaryTree, BTreeDelete) {
    // arrange
    BTreeNode *root = nullptr;
    BTreeInsert(&root, 77);
    BTreeInsert(&root, 19);
    BTreeInsert(&root, 22);
    BTreeInsert(&root, 106);
    BTreeInsert(&root, 99);
    BTreeInsert(&root, 80);
    BTreeInsert(&root, 444);
    BTreeInsert(&root, -568);
    BTreeInsert(&root, -66);

    // act
    BTreeDelete(&root, 77);
    BTreeDelete(&root, -568);
    BTreeDelete(&root, 22);


    // expect    
    EXPECT_EQ(root->value, 80);
    EXPECT_EQ(root->right->left->left, nullptr);
    EXPECT_EQ(root->left->left->value, -66);
    EXPECT_EQ(root->left->left->right, nullptr);
    EXPECT_EQ(root->left->right, nullptr); // node 22 soulde be deleted
}

TEST(BinaryTree, BTreeHasNode) {
    // arrange
    BTreeNode *root = nullptr;
    bool insertSuccessful = true;
    bool insertFail = false;
    BTreeInsert(&root, 77);
    BTreeInsert(&root, 19);
    BTreeInsert(&root, 22);
    BTreeInsert(&root, 106);
    BTreeInsert(&root, 444);
    BTreeInsert(&root, -568);
    BTreeInsert(&root, -66);

    // act
    insertSuccessful = BTreeHasNode(root, 77);
    insertSuccessful = BTreeHasNode(root, 19);
    insertSuccessful = BTreeHasNode(root, 444);
    insertFail = BTreeHasNode(root, 4);
    insertFail = BTreeHasNode(root, 999);

    // expect    
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
}

TEST(BinaryTree, BTreeDepth) {
    // arrange
    BTreeNode *root = nullptr;
    int depth = 0;
    BTreeInsert(&root, 77);
    BTreeInsert(&root, 19);
    BTreeInsert(&root, 22);
    BTreeInsert(&root, 106);
    BTreeInsert(&root, 444);
    BTreeInsert(&root, -568);
    BTreeInsert(&root, -66);
    BTreeInsert(&root, -900);

    // act
    depth = BTreeDepth(root);

    // expect    
    EXPECT_EQ(depth, 4);
}
