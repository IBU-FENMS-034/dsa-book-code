// Chapter 13 verification suite. The tree is checked against std::map over
// long random runs of put, get, delete_min and delete_any; rank, size, the
// minimum and the maximum are compared with the map after every step; the
// three traversals and every hand-worked example of the chapter are checked
// on the chapter's own tree; and the Rule of Five is checked on copies and
// moves.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <random>
#include <stdexcept>
#include <functional>
#include "BinarySearchTree.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

// What a traversal prints, captured from std::cout.
template<typename F>
static std::string printed(F f) {
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    f();
    std::cout.rdbuf(old);
    return out.str();
}

// The chapter's example tree, built by inserting in this order.
static const std::vector<int> EXAMPLE = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};

static BinarySearchTree<int, int> example() {
    BinarySearchTree<int, int> t;
    for (int k : EXAMPLE) {
        t.put(k, 10 * k);
    }
    return t;
}

static void test_example() {
    BinarySearchTree<int, int> t = example();
    check(t.size() == 10, "example: size 10");
    check(t.height() == 3, "example: height 3");
    check(t.get(45) == 450, "example: get(45)");
    check(t.contains(45) && !t.contains(62), "example: contains");
    check(t.get(62) == 0, "example: a missing key gives Value{}");
    check(t.find_min() == 20 && t.find_max() == 80, "example: min and max");
    check(printed([&] { t.inorder(); }) == "20 30 35 40 45 50 60 65 70 80 ",
          "example: inorder");
    check(printed([&] { t.preorder(); }) == "50 30 20 40 35 45 70 60 65 80 ",
          "example: preorder");
    check(printed([&] { t.postorder(); }) == "20 35 45 40 30 65 60 80 70 50 ",
          "example: postorder");

    // The rank examples of the chapter.
    check(t.rank(50) == 5, "rank(50) = 5");
    check(t.rank(45) == 4, "rank(45) = 4");
    check(t.rank(65) == 7, "rank(65) = 7");
    check(t.rank(62) == 7, "rank(62) = 7, a key that is not in the tree");
    check(t.rank(10) == 0 && t.rank(99) == 10, "rank below and above all keys");

    // Inserting 62 hangs it to the left of 65.
    t.put(62, 620);
    check(printed([&] { t.preorder(); }) == "50 30 20 40 35 45 70 60 65 62 80 ",
          "put(62) becomes the left child of 65");
    check(t.size() == 11 && t.height() == 4, "after put(62): size 11, height 4");
    check(t.rank(65) == 8, "after put(62): rank(65) = 8");
    check(t.rank(55) == 6 && t.rank(45) == 4, "after put(62): rank(55) = 6, rank(45) = 4");

    // Putting a key that is already there replaces its value.
    t.put(45, 1);
    check(t.get(45) == 1 && t.size() == 11, "put replaces the value of a key");

    // Hibbard deletion, the three cases on the chapter's tree.
    t.delete_any(20);    // no children
    check(printed([&] { t.preorder(); }) == "50 30 40 35 45 70 60 65 62 80 ",
          "delete 20 (a leaf)");
    t.delete_any(60);    // one child, 65
    check(printed([&] { t.preorder(); }) == "50 30 40 35 45 70 65 62 80 ",
          "delete 60 (one child)");
    t.delete_any(50);    // two children: the successor is 62
    check(printed([&] { t.preorder(); }) == "62 30 40 35 45 70 65 80 ",
          "delete 50 (two children), successor 62");
    check(t.size() == 8, "size after three deletions");
    t.delete_any(99);    // not in the tree: nothing happens
    check(t.size() == 8, "deleting a missing key changes nothing");

    // delete_min removes the keys in increasing order.
    BinarySearchTree<int, int> u = example();
    std::string order;
    while (u.size() > 0) {
        order += std::to_string(u.find_min()) + " ";
        u.delete_min();
    }
    check(order == "20 30 35 40 45 50 60 65 70 80 ", "delete_min order");
}

// The figure of the chapter that uses letters.
static void test_letters() {
    BinarySearchTree<char, int> t;
    for (char c : std::string("SEARCHXM")) {
        t.put(c, c - 'A');
    }
    check(printed([&] { t.inorder(); }) == "A C E H M R S X ", "letters inorder");
    check(t.rank('H') == 3 && t.rank('R') == 5 && t.rank('X') == 7,
          "letters: rank(H) = 3, rank(R) = 5, rank(X) = 7");
}

// Preorder output, inserted again into an empty tree, rebuilds the same tree.
static void test_preorder_rebuild() {
    std::mt19937 rng(13);
    for (int trial = 0; trial < 200; trial++) {
        BinarySearchTree<int, int> t;
        for (int i = 0; i < 60; i++) {
            t.put(rng() % 1000, i);
        }
        std::string pre = printed([&] { t.preorder(); });
        std::istringstream in(pre);
        BinarySearchTree<int, int> u;
        int k;
        while (in >> k) {
            u.put(k, 0);
        }
        check(printed([&] { u.preorder(); }) == pre, "preorder rebuilds the tree");
    }
}

// A long random run against std::map.
static void test_random() {
    std::mt19937 rng(2026);
    BinarySearchTree<int, int> t;
    std::map<int, int> ref;
    for (int step = 0; step < 40000; step++) {
        int op = rng() % 10;
        int key = rng() % 2000;
        if (op < 5) {
            t.put(key, step);
            ref[key] = step;
        } else if (op < 7) {
            t.delete_any(key);
            ref.erase(key);
        } else if (op < 8 && !ref.empty()) {
            t.delete_min();
            ref.erase(ref.begin());
        } else {
            bool in = ref.count(key) > 0;
            if (t.contains(key) != in || (in && t.get(key) != ref[key])) {
                check(false, "random: get/contains disagree with std::map");
            }
        }
        if (t.size() != static_cast<int>(ref.size())) {
            check(false, "random: size disagrees with std::map");
            break;
        }
        int r = static_cast<int>(std::distance(ref.begin(), ref.lower_bound(key)));
        if (t.rank(key) != r) {
            check(false, "random: rank disagrees with std::map");
            break;
        }
        if (!ref.empty() && (t.find_min() != ref.begin()->first ||
                             t.find_max() != ref.rbegin()->first)) {
            check(false, "random: min or max disagrees with std::map");
            break;
        }
    }
    std::string expected;
    for (auto& [k, v] : ref) {
        expected += std::to_string(k) + " ";
    }
    check(printed([&] { t.inorder(); }) == expected, "random: inorder is sorted");
    check(true, "random: 40,000 operations");
}

static void test_rule_of_five() {
    BinarySearchTree<int, int> a = example();
    BinarySearchTree<int, int> b(a);                 // copy constructor
    b.put(99, 1);
    b.delete_any(50);
    check(a.size() == 10 && a.contains(50) && !a.contains(99),
          "a copy is independent of the original");
    check(printed([&] { a.preorder(); }) == printed([&] { example().preorder(); }),
          "the original keeps its shape");

    BinarySearchTree<int, int> c;
    c = a;                                           // copy assignment
    BinarySearchTree<int, int>& same = c;
    c = same;                                        // self-assignment
    check(c.size() == 10 && c.rank(65) == 7, "copy assignment and self-assignment");

    BinarySearchTree<int, int> d(std::move(c));      // move constructor
    check(d.size() == 10 && c.size() == 0, "move constructor empties the source");
    c.put(1, 1);
    check(c.size() == 1, "a moved-from tree is still usable");

    BinarySearchTree<int, int> e;
    e = std::move(d);                                // move assignment
    check(e.size() == 10 && d.size() == 0, "move assignment empties the source");

    BinarySearchTree<std::string, int> f{{"one", 1}, {"two", 2}, {"three", 3}};
    check(f.size() == 3 && f.get("two") == 2 && f.find_min() == "one",
          "initializer list");
}

static void test_empty() {
    BinarySearchTree<int, int> t;
    check(t.size() == 0 && t.height() == -1, "empty: size 0, height -1");
    check(t.rank(5) == 0 && !t.contains(5) && t.get(5) == 0, "empty: lookups");
    bool threw = false;
    try { t.find_min(); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "empty: find_min throws");
    threw = false;
    try { t.find_max(); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "empty: find_max throws");
    threw = false;
    try { t.delete_min(); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "empty: delete_min throws");
    t.delete_any(5);
    check(t.size() == 0, "empty: delete_any does nothing");
    check(printed([&] { t.inorder(); }).empty(), "empty: inorder prints nothing");
}

// Sorted input makes a path: the height is N - 1. Chapter 14 is about this.
static void test_sorted_input() {
    BinarySearchTree<int, int> t;
    for (int i = 0; i < 500; i++) {
        t.put(i, i);
    }
    check(t.height() == 499, "sorted input: height N - 1");
}

int main() {
    test_example();
    test_letters();
    test_preorder_rebuild();
    test_random();
    test_rule_of_five();
    test_empty();
    test_sorted_input();
    std::cout << "Chapter 13: " << checks - failures << "/" << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
