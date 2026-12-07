// The binary search tree of Chapter 13 on the chapter's example, and on a
// small word count. The output is quoted in the chapter.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp && ./demo
#include <iostream>
#include <sstream>
#include <string>
#include "BinarySearchTree.h"

void example_demo() {
    BinarySearchTree<int, std::string> tree;
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    for (int k : keys) {
        tree.put(k, "value of " + std::to_string(k));
    }

    std::cout << "size " << tree.size() << ", height "
              << tree.height() << "\n";
    std::cout << "min " << tree.find_min() << ", max "
              << tree.find_max() << "\n";
    std::cout << "get(45): " << tree.get(45) << "\n";
    std::cout << "rank(45): " << tree.rank(45) << "\n";
    std::cout << "inorder:   "; tree.inorder();   std::cout << "\n";
    std::cout << "preorder:  "; tree.preorder();  std::cout << "\n";
    std::cout << "postorder: "; tree.postorder(); std::cout << "\n";

    tree.put(62, "value of 62");
    std::cout << "with 62:    "; tree.preorder(); std::cout << "\n";
    tree.delete_any(20);
    std::cout << "without 20: "; tree.preorder(); std::cout << "\n";
    tree.delete_any(60);
    std::cout << "without 60: "; tree.preorder(); std::cout << "\n";
    tree.delete_any(50);
    std::cout << "without 50: "; tree.preorder(); std::cout << "\n";
}

void word_count_demo() {
    std::string text =
        "the cat saw the dog and the dog saw the cat run";
    BinarySearchTree<std::string, int> counts;
    std::istringstream in(text);
    std::string word;
    while (in >> word) {
        counts.put(word, counts.get(word) + 1);
    }
    std::cout << counts.size() << " different words: ";
    counts.inorder();
    std::cout << "\n";
    std::cout << "the " << counts.get("the") << ", dog "
              << counts.get("dog") << ", run "
              << counts.get("run") << ", bird "
              << counts.get("bird") << "\n";
}

int main() {
    example_demo();
    word_count_demo();
    return 0;
}
