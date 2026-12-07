// The 2-3 tree of Chapter 14 on keys that arrive in increasing order,
// which is the worst case of a binary search tree, and on the word
// count of Chapter 13. The output is quoted in the chapter.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp && ./demo
#include <iostream>
#include <sstream>
#include <string>
#include "TwoThreeTree.h"

void increasing_demo() {
    TwoThreeTree<int, int> tree;
    for (int k = 1; k <= 10; k++) {
        tree.put(k, k * k);
    }
    std::cout << tree.levels();
    std::cout << "size " << tree.size() << ", height "
              << tree.height() << ", nodes "
              << tree.node_count() << "\n";
    tree.delete_any(4);
    tree.delete_any(5);
    std::cout << tree.levels();
    std::cout << "get(7) = " << tree.get(7) << "\n";
}

void word_count_demo() {
    std::string text =
        "the cat saw the dog and the dog saw the cat run";
    TwoThreeTree<std::string, int> counts;
    std::istringstream in(text);
    std::string word;
    while (in >> word) {
        counts.put(word, counts.get(word) + 1);
    }
    std::cout << counts.size() << " different words: ";
    counts.inorder();
    std::cout << "\n" << counts.levels();
}

int main() {
    increasing_demo();
    std::cout << "\n";
    word_count_demo();
}
