#ifndef CH11_BINARY_TREE_H
#define CH11_BINARY_TREE_H

#include <vector>
#include "TreeNode.h"
#include "../ch04/Queue.h"

// Three things to do with a tree of TreeNodes: visit it level by level, build
// a complete one from an array, and free one. None of them is recursive.
namespace BinaryTree {
    // The keys of the tree, level by level, each level from left to right.
    template<typename Data>
    std::vector<Data> level_order(TreeNode<Data>* root);

    // A complete tree whose positions 1 to len hold arr[0] to arr[len - 1].
    template<typename Data>
    TreeNode<Data>* from_array(const Data* arr, int len);

    // Delete every node of the tree.
    template<typename Data>
    void destroy(TreeNode<Data>* root);
}

#include "BinaryTree.tpp"

#endif
