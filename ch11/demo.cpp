// The demo printed in Chapter 11: level order on the ten-key complete
// tree of the chapter, built from its array, and on the expression tree for
// (3 + 4) * 2, built node by node.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp && ./demo
#include <iostream>
#include <string>
#include "BinaryTree.h"

void level_order_demo() {
    int arr[] = {90, 76, 85, 44, 70, 63, 22, 13, 38, 51};
    TreeNode<int>* root = BinaryTree::from_array(arr, 10);
    for (int key : BinaryTree::level_order(root)) {
        std::cout << key << " ";
    }
    std::cout << "\n";
    BinaryTree::destroy(root);

    // (3 + 4) * 2: operators inside, numbers at the leaves
    auto* times = new TreeNode<std::string>("*");
    times->left = new TreeNode<std::string>("+");
    times->right = new TreeNode<std::string>("2");
    times->left->left = new TreeNode<std::string>("3");
    times->left->right = new TreeNode<std::string>("4");
    for (const std::string& key :
         BinaryTree::level_order(times)) {
        std::cout << key << " ";
    }
    std::cout << "\n";
    BinaryTree::destroy(times);
}

int main() {
    level_order_demo();
}
