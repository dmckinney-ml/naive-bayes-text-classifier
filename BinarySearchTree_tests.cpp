// Project UID db1f506d06d84ab787baf250c265e24e

#include "BinarySearchTree.h"
#include "unit_test_framework.h"
#include <sstream>
#include <string>




TEST(test_stub) {
    // Add your tests here
    ASSERT_TRUE(true);
}

TEST(test_empty_impl) {
    BinarySearchTree<int> tree;
    ASSERT_TRUE(tree.empty());
}

TEST(test_empty_impl_not_empty) {
    BinarySearchTree<int> tree;
    tree.insert(4);
    tree.insert(9);
    ASSERT_FALSE(tree.empty());
}

TEST(test_empty_impl_one) {
    BinarySearchTree<int> tree;
    tree.insert(4);
    ASSERT_FALSE(tree.empty());
}

TEST(test_size_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(4);
    tree.insert(9);
    tree.insert(6);
    
    ASSERT_EQUAL(tree.size(), 4);
}

TEST(test_size_impl_empty) {
    BinarySearchTree<int> tree;
    ASSERT_EQUAL(tree.size(), 0);
}

TEST(test_height_impl) {
    BinarySearchTree<int> tree;
    
    ASSERT_EQUAL(tree.height(), 0);
}

TEST(test_height_only_one_impl) {
    BinarySearchTree<int> tree;
    tree.insert(1);
    ASSERT_EQUAL(tree.height(), 1);
}

TEST(test_height_uneven_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(4);
    tree.insert(9);
    tree.insert(6);
    
    ASSERT_EQUAL(tree.height(), 3);
}

TEST(test_height_impl_equal) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(4);
    tree.insert(90);
    
    ASSERT_EQUAL(tree.height(), 2);
}

TEST(test_height_impl_different) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(4);
    tree.insert(90);
    tree.insert(3);
    
    ASSERT_EQUAL(tree.height(), 3);
}

TEST(test_copy_all_even_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(8);
    tree.insert(2);
    tree.insert(4);
    tree.insert(7);
    tree.insert(9);
    
    BinarySearchTree<int> newtree(tree);
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    
    std::string correct = "2 3 4 5 7 8 9 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}


TEST(test_copy_all_uneven_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(8);
    tree.insert(2);
    
    BinarySearchTree<int> newtree(tree);
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    std::string correct = "2 3 5 8 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}

TEST(test_copy_all_equals_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(8);
    tree.insert(2);
    
    BinarySearchTree<int> newtree;
    newtree.insert(5);
    newtree = tree;
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    std::string correct = "2 3 5 8 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}

TEST(test_copy_all_equals_uneven_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(8);
    tree.insert(2);
    
    BinarySearchTree<int> newtree;
    newtree.insert(5);
    newtree.insert(6);
    newtree.insert(7);
    newtree.insert(1);
    newtree.insert(2);
    newtree = tree;
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    std::string correct = "2 3 5 8 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}

TEST(test_copy_all_inarow_right_impl) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(6);
    tree.insert(7);
    tree.insert(8);
    
    BinarySearchTree<int> newtree(tree);
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    std::string correct = "5 6 7 8 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}

TEST(test_copy_all_inarow_left_impl) {
    BinarySearchTree<int> tree;
    tree.insert(4);
    tree.insert(3);
    tree.insert(2);
    tree.insert(1);
    
    BinarySearchTree<int> newtree(tree);
    
    std::ostringstream oss_inorder;
    newtree.traverse_inorder(oss_inorder);
    
    std::string correct = "1 2 3 4 ";
    
    ASSERT_TRUE(oss_inorder.str() == correct);
}

TEST(test_copy_all_preorder_impl) {
    BinarySearchTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(1);
    tree.insert(8);
    tree.insert(20);
    tree.insert(6);
    tree.insert(9);
    tree.insert(17);
    
    BinarySearchTree<int> newtree(tree);
    
    std::ostringstream oss_preorder;
    newtree.traverse_preorder(oss_preorder);
    
    std::string correct = "10 5 1 8 6 9 15 20 17 ";
    
    ASSERT_TRUE(oss_preorder.str() == correct);
}

TEST(test_find_even_impl) {
    BinarySearchTree<int> tree;
    tree.insert(4);
    tree.insert(3);
    tree.insert(2);
    tree.insert(1);
    
    BinarySearchTree<int>::Iterator it = tree.begin();
    
    ++++it;
    ASSERT_TRUE(it == tree.find(3));
}

TEST(test_find_impl_full) {
    BinarySearchTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(8);
    tree.insert(2);
    tree.insert(4);
    tree.insert(7);
    tree.insert(9);
    
    BinarySearchTree<int>::Iterator it = tree.max_element();
    
    ASSERT_TRUE(tree.find(9) == it);
}

TEST(test_find_impl_empty) {
    BinarySearchTree<int> tree;
    
    ASSERT_TRUE(tree.find(5) == tree.end());
}

TEST(test_min_greater_impl) {
    BinarySearchTree<int> tree;
    tree.insert(15);
    tree.insert(1);
    tree.insert(8);
    tree.insert(20);
    tree.insert(17);
    
    BinarySearchTree<int>::Iterator it = tree.min_greater_than(17);
    
    ASSERT_TRUE(it == tree.find(20));
}

TEST(test_min_greater_than_one_impl) {
    BinarySearchTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(1);
    tree.insert(8);
    tree.insert(20);
    tree.insert(6);
    tree.insert(9);
    
    BinarySearchTree<int>::Iterator it = tree.min_greater_than(1);
    
    ASSERT_TRUE(it == tree.find(5));
}

TEST(test_check_sorting_invariants_impl) {
    BinarySearchTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(1);
    tree.insert(8);
    tree.insert(20);
    tree.insert(6);
    tree.insert(9);
    tree.insert(17);
    
    bool b = tree.check_sorting_invariant();
    
    ASSERT_TRUE(b);
}

TEST(test_check_sorting_invariants_false_impl) {
    BinarySearchTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(3);
    
    BinarySearchTree<int>::Iterator it = tree.min_greater_than(3);
    *it = 12;
    
    bool b = tree.check_sorting_invariant();
    ASSERT_FALSE(b);
    
    BinarySearchTree<int> other_tree;
    other_tree.insert(5);
    other_tree.insert(3);
    other_tree.insert(2);
    other_tree.insert(4);
    other_tree.insert(7);
    other_tree.insert(8);
    other_tree.insert(6);
    
    BinarySearchTree<int>::Iterator ot = other_tree.min_greater_than(3);
    BinarySearchTree<int>::Iterator other = other_tree.min_greater_than(5);
    
    *ot = 10;
    

    bool c = other_tree.check_sorting_invariant();
    ASSERT_FALSE(c);
    
    *ot = 4;
    *other = 1;
    bool d = other_tree.check_sorting_invariant();
    
    ASSERT_FALSE(d);
}


TEST_MAIN()
