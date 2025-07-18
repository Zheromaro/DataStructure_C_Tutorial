#include "gtest/gtest.h"
#include <gmock/gmock.h>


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

TEST(AVLTree, AVLTreeInsert) {
    // arrange
    AVLTreeNode *root1 = nullptr;
    AVLTreeNode *root2 = nullptr;
    AVLTreeNode *root3 = nullptr;
    AVLTreeNode *root4 = nullptr;

    // act
    root1 = AVLTreeInsert(root1, 77);
    root1 = AVLTreeInsert(root1, 19);
    root1 = AVLTreeInsert(root1, 5);

    // expect RR rotation & insertion
    EXPECT_NE(root1, nullptr);
    EXPECT_NE(root1->right, nullptr);
    EXPECT_NE(root1->left, nullptr);
    EXPECT_EQ(root1->value, 19);
    EXPECT_EQ(root1->right->value, 77);
    EXPECT_EQ(root1->left->value, 5);

    // act
    root2 = AVLTreeInsert(root2, 77);
    root2 = AVLTreeInsert(root2, 108);
    root2 = AVLTreeInsert(root2, 655);

    // expect LL rotation
    EXPECT_EQ(root2->value,108);
    EXPECT_EQ(root2->right->value, 655);
    EXPECT_EQ(root2->left->value, 77);

    // act
    root3 = AVLTreeInsert(root3, 77);
    root3 = AVLTreeInsert(root3, 40);
    root3 = AVLTreeInsert(root3, 66);

    // expect LR rotation
    EXPECT_EQ(root3->value,66);
    EXPECT_EQ(root3->right->value, 77);
    EXPECT_EQ(root3->left->value, 40);

    // act
    root4 = AVLTreeInsert(root4, 77);
    root4 = AVLTreeInsert(root4, 108);
    root4 = AVLTreeInsert(root4, 91);

    // expect RL rotation
    EXPECT_EQ(root4->value,91);
    EXPECT_EQ(root4->right->value, 108);
    EXPECT_EQ(root4->left->value, 77);
}

TEST(AVLTree, AVLTreeDelete) {
    // arrange
    AVLTreeNode *root1 = nullptr;
    AVLTreeNode *root2 = nullptr;
    AVLTreeNode *root3 = nullptr;
    AVLTreeNode *root4 = nullptr;
    root1 = AVLTreeInsert(root1, 19);
    root1 = AVLTreeInsert(root1, 22);
    root1 = AVLTreeInsert(root1, 122);
    root1 = AVLTreeInsert(root1, -568);
    root1 = AVLTreeInsert(root1, -66);

    root2 = AVLTreeInsert(root2, 50);
    root2 = AVLTreeInsert(root2, 40);
    root2 = AVLTreeInsert(root2, 60);
    root2 = AVLTreeInsert(root2, 45);

    root3 = AVLTreeInsert(root3, -19);
    root3 = AVLTreeInsert(root3, -22);
    root3 = AVLTreeInsert(root3, -122);
    root3 = AVLTreeInsert(root3, 568);
    root3 = AVLTreeInsert(root3, 66);

    root4 = AVLTreeInsert(root4, -50);
    root4 = AVLTreeInsert(root4, -40);
    root4 = AVLTreeInsert(root4, -60);
    root4 = AVLTreeInsert(root4, -45);
    
    // act
    root1 = AVLTreeDelete(root1, 122);

    // expect R0 & R1 rotation
    EXPECT_EQ(root1->value, -66);
    EXPECT_EQ(root1->right->value, 22);
    EXPECT_EQ(root1->left->value, -568);
    EXPECT_EQ(root1->right->left->value, 19);
    
    // act
    root2 = AVLTreeDelete(root2, 60);

    // expect R(-1)
    EXPECT_EQ(root2->value, 45);
    EXPECT_EQ(root2->right->value, 50);
    EXPECT_EQ(root2->left->value, 40);

    // act
    root3 = AVLTreeDelete(root3, -122);


    // expect L(-1) & L0 rotation
    EXPECT_EQ(root3->value, 66);
    EXPECT_EQ(root3->right->value, 568);
    EXPECT_EQ(root3->left->value, -22);
    EXPECT_EQ(root3->left->right->value, -19);

    
    // act
    root4 = AVLTreeDelete(root4, -60);

    // expect L1
    EXPECT_EQ(root4->value, -45);
    EXPECT_EQ(root4->right->value, -40);
    EXPECT_EQ(root4->left->value, -50);
}

TEST(AVLTree, AVLTreeHasNode) {
    // arrange
    AVLTreeNode *root = nullptr;
    bool insertSuccessful = true;
    bool insertFail = false;
    root = AVLTreeInsert(root, 77);
    root = AVLTreeInsert(root, 19);
    root = AVLTreeInsert(root, 22);
    root = AVLTreeInsert(root, 106);
    root = AVLTreeInsert(root, 444);
    root = AVLTreeInsert(root, -568);
    root = AVLTreeInsert(root, -66);

    // act
    insertSuccessful = AVLTreeHasNode(root, 77);
    insertSuccessful = AVLTreeHasNode(root, 19);
    insertSuccessful = AVLTreeHasNode(root, 444);
    insertFail = AVLTreeHasNode(root, 4);
    insertFail = AVLTreeHasNode(root, 999);

    // expect    
    EXPECT_TRUE(insertSuccessful);
    EXPECT_FALSE(insertFail);
}

TEST(AVLTree, AVLTreeDepth) {
    // arrange
    AVLTreeNode *root = nullptr;
    int depth = 0;
    root = AVLTreeInsert(root, 77);
    root = AVLTreeInsert(root, 19);
    root = AVLTreeInsert(root, 22);
    root = AVLTreeInsert(root, 106);
    root = AVLTreeInsert(root, 444);
    root = AVLTreeInsert(root, -568);
    root = AVLTreeInsert(root, -66);
    root = AVLTreeInsert(root, -900);

    // act
    depth = AVLTreeDepth(root);

    // expect    
    EXPECT_EQ(depth, 4);
}
