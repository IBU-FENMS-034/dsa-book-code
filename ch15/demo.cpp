// The red-black tree of Chapter 15 on keys that arrive in
// increasing order, the worst case of a binary search tree,
// and on eight letters with two deletions of the minimum.
// The output is quoted in the chapter.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp && ./demo
#include <iostream>
#include "RedBlackTree.h"

void increasing_demo() {
    RedBlackTree<int, int> tree;
    for (int k = 1; k <= 10; k++) {
        tree.put(k, k * k);
    }
    std::cout << tree.levels();
    std::cout << "size " << tree.size() << ", height "
              << tree.height() << ", red links "
              << tree.red_count() << "\n";
    tree.delete_any(4);
    tree.delete_any(5);
    std::cout << tree.levels();
    std::cout << "get(7) = " << tree.get(7) << "\n";
}

void letters_demo() {
    RedBlackTree<char, int> rbt;
    rbt.put('T', 1);
    rbt.put('E', 2);
    rbt.put('X', 3);
    rbt.put('A', 4);
    rbt.put('R', 5);
    rbt.put('C', 6);
    rbt.put('H', 7);
    rbt.put('M', 8);
    std::cout << rbt.levels();
    std::cout << "min " << rbt.find_min();
    rbt.delete_min();
    std::cout << ", then " << rbt.find_min();
    rbt.delete_min();
    std::cout << ", then " << rbt.find_min() << "\n";
    rbt.delete_any('H');
    std::cout << rbt.levels();
    std::cout << "size " << rbt.size() << ", get('H') = "
              << rbt.get('H') << "\n";
}

int main() {
    increasing_demo();
    letters_demo();
}
