#include <gtest/gtest.h>


extern "C" {
#include "AVLTree.h"
}

struct AVLTreeNode
{
    int value;
    AVLTreeNode *left;
    AVLTreeNode *right;
    int height;
};

TEST(AVLTree, AVLTreeAdd) {
    // arrange
    AVLTreeNode *root1 = nullptr;
    AVLTreeNode *root2 = nullptr;
    AVLTreeNode *root3 = nullptr;
    AVLTreeNode *root4 = nullptr;

    // act
    root1 = AVLTreeAdd(root1, 77);
    root1 = AVLTreeAdd(root1, 19);
    root1 = AVLTreeAdd(root1, 5);

    // expect RR rotation & insertion
    EXPECT_NE(root1, nullptr);
    EXPECT_NE(root1->right, nullptr);
    EXPECT_NE(root1->left, nullptr);
    EXPECT_EQ(root1->value, 19);
    EXPECT_EQ(root1->right->value, 77);
    EXPECT_EQ(root1->left->value, 5);

    // act
    root2 = AVLTreeAdd(root2, 77);
    root2 = AVLTreeAdd(root2, 108);
    root2 = AVLTreeAdd(root2, 655);

    // expect LL rotation
    EXPECT_EQ(root2->value,108);
    EXPECT_EQ(root2->right->value, 655);
    EXPECT_EQ(root2->left->value, 77);

    // act
    root3 = AVLTreeAdd(root3, 77);
    root3 = AVLTreeAdd(root3, 40);
    root3 = AVLTreeAdd(root3, 66);

    // expect LR rotation
    EXPECT_EQ(root3->value,66);
    EXPECT_EQ(root3->right->value, 77);
    EXPECT_EQ(root3->left->value, 40);

    // act
    root4 = AVLTreeAdd(root4, 77);
    root4 = AVLTreeAdd(root4, 108);
    root4 = AVLTreeAdd(root4, 91);

    // expect RL rotation
    EXPECT_EQ(root4->value,91);
    EXPECT_EQ(root4->right->value, 108);
    EXPECT_EQ(root4->left->value, 77);
}

TEST(AVLTree, AVLTreeRemove) {
    // arrange
    AVLTreeNode *root1 = nullptr;
    AVLTreeNode *root2 = nullptr;
    AVLTreeNode *root3 = nullptr;
    AVLTreeNode *root4 = nullptr;
    root1 = AVLTreeAdd(root1, 19);
    root1 = AVLTreeAdd(root1, 22);
    root1 = AVLTreeAdd(root1, 122);
    root1 = AVLTreeAdd(root1, -568);
    root1 = AVLTreeAdd(root1, -66);

    root2 = AVLTreeAdd(root2, 50);
    root2 = AVLTreeAdd(root2, 40);
    root2 = AVLTreeAdd(root2, 60);
    root2 = AVLTreeAdd(root2, 45);

    root3 = AVLTreeAdd(root3, -19);
    root3 = AVLTreeAdd(root3, -22);
    root3 = AVLTreeAdd(root3, -122);
    root3 = AVLTreeAdd(root3, 568);
    root3 = AVLTreeAdd(root3, 66);

    root4 = AVLTreeAdd(root4, -50);
    root4 = AVLTreeAdd(root4, -40);
    root4 = AVLTreeAdd(root4, -60);
    root4 = AVLTreeAdd(root4, -45);
    
    // act
    root1 = AVLTreeRemove(root1, 122);

    // expect R0 & R1 rotation
    EXPECT_EQ(root1->value, -66);
    EXPECT_EQ(root1->right->value, 22);
    EXPECT_EQ(root1->left->value, -568);
    EXPECT_EQ(root1->right->left->value, 19);
    
    // act
    root2 = AVLTreeRemove(root2, 60);

    // expect R(-1)
    EXPECT_EQ(root2->value, 45);
    EXPECT_EQ(root2->right->value, 50);
    EXPECT_EQ(root2->left->value, 40);

    // act
    root3 = AVLTreeRemove(root3, -122);


    // expect L(-1) & L0 rotation
    EXPECT_EQ(root3->value, 66);
    EXPECT_EQ(root3->right->value, 568);
    EXPECT_EQ(root3->left->value, -22);
    EXPECT_EQ(root3->left->right->value, -19);

    
    // act
    root4 = AVLTreeRemove(root4, -60);

    // expect L1
    EXPECT_EQ(root4->value, -45);
    EXPECT_EQ(root4->right->value, -40);
    EXPECT_EQ(root4->left->value, -50);
}

TEST(AVLTree, AVLTreeHas) {
    // arrange
    AVLTreeNode *root = nullptr;
    bool insertSuccessful = true;
    bool insertFail = false;
    root = AVLTreeAdd(root, 77);
    root = AVLTreeAdd(root, 19);
    root = AVLTreeAdd(root, 22);
    root = AVLTreeAdd(root, 106);
    root = AVLTreeAdd(root, 444);
    root = AVLTreeAdd(root, -568);
    root = AVLTreeAdd(root, -66);

    // act
    insertSuccessful = AVLTreeHas(root, 77);
    insertSuccessful = AVLTreeHas(root, 19);
    insertSuccessful = AVLTreeHas(root, 444);
    insertFail = AVLTreeHas(root, 4);
    insertFail = AVLTreeHas(root, 999);

    // expect    
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
}

TEST(AVLTree, AVLTreeDepth) {
    // arrange
    AVLTreeNode *root = nullptr;
    int depth = 0;
    root = AVLTreeAdd(root, 77);
    root = AVLTreeAdd(root, 19);
    root = AVLTreeAdd(root, 22);
    root = AVLTreeAdd(root, 106);
    root = AVLTreeAdd(root, 444);
    root = AVLTreeAdd(root, -568);
    root = AVLTreeAdd(root, -66);
    root = AVLTreeAdd(root, -900);

    // act
    depth = AVLTreeDepth(root);

    // expect    
    EXPECT_EQ(depth, 4);
}
