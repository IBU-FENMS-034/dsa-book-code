// Chapter 15 verification suite. The red-black tree is checked
// against std::map over long random runs of put, get, contains,
// delete_min and delete_any, and after every step it is checked to
// be a valid left-leaning red-black tree: keys in symmetric order,
// correct sizes, a black root, no red right link, no two red links
// in a row and the same number of black links on every path. Every
// insertion is checked to build exactly the 2-3 tree that Chapter
// 14's TwoThreeTree builds from the same keys. Every hand-worked
// example of the chapter is checked on the exact tree the chapter
// draws, the heights are checked against Proposition 15.4 for every
// N up to 3,000, and the Rule of Five is checked on copies and
// moves.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "RedBlackTree.h"

// Chapter 14's 2-3 tree also calls its node type Node, so it goes
// in a namespace of its own. Its standard headers are included
// above, so that none of them ends up inside the namespace.
namespace ch14 {
#include "../ch14/TwoThreeTree.h"
}

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

template<typename Key>
static RedBlackTree<Key, int> build(const std::vector<Key>& keys) {
    RedBlackTree<Key, int> t;
    for (const Key& k : keys) {
        t.put(k, 0);
    }
    return t;
}

static std::vector<char> letters(const std::string& s) {
    return std::vector<char>(s.begin(), s.end());
}

// The example of Chapter 14, Figure 14.2, which this chapter draws
// as a red-black tree in Figure 15.2.
static const std::string LETTERS = "HAERMPLCXSJ";
static const std::string LETTERS_TREE =
    "[M]\n[E J] [R]\n[A C] [H] [L] [P] [S X]\n";

static void test_examples() {
    std::cout << "examples of the chapter\n";
    RedBlackTree<char, int> t = build(letters(LETTERS));
    check(t.is_valid(), "the letters tree is valid");
    check(t.levels() == LETTERS_TREE, "the letters tree is Figure 14.2");
    check(t.height() == 4 && t.red_count() == 3,
          "the letters tree: height 4, three red links");

    // Inserting into a 2-node: the new key is smaller, or larger.
    RedBlackTree<char, int> a = build(letters("BA"));
    check(a.levels() == "[A B]\n" && a.red_count() == 1, "A into B");
    RedBlackTree<char, int> b = build(letters("AB"));
    check(b.levels() == "[A B]\n" && b.red_count() == 1, "B into A");

    // Inserting into a 3-node A C: larger, smaller, between.
    for (std::string s : {"CAE", "CEA", "ECA", "CAB", "ACB"}) {
        RedBlackTree<char, int> x = build(letters(s));
        bool ok = x.is_valid() && x.red_count() == 0 && x.height() == 1;
        check(ok, "three keys give a black 2-node with two children: " + s);
    }
    check(build(letters("CAE")).levels() == "[C]\n[A] [E]\n",
          "E into A C");
    check(build(letters("CEA")).levels() == "[C]\n[A] [E]\n",
          "A into C E");
    check(build(letters("ACB")).levels() == "[B]\n[A] [C]\n",
          "B into A C");

    // The cascade of Figure 15.6 (Chapter 14's Figure 14.5): L into
    // E R / A C, H P, S X makes two splits and a new root.
    RedBlackTree<char, int> c = build(letters("RSHAEPCX"));
    check(c.levels() == "[E R]\n[A C] [H P] [S X]\n", "before L");
    c.put('L', 0);
    check(c.is_valid(), "after L, valid");
    check(c.levels() == "[L]\n[E] [R]\n[A C] [H] [P] [S X]\n",
          "after L, Figure 15.6");

    // The deletions of Exercise 9: delete_min on the letters tree.
    RedBlackTree<char, int> d = build(letters(LETTERS));
    d.delete_min();
    check(d.is_valid() && d.levels() ==
          "[M]\n[E J] [R]\n[C] [H] [L] [P] [S X]\n",
          "delete_min removes A from the 3-node A C");
    d.delete_min();
    check(d.is_valid() && d.levels() ==
          "[M]\n[J] [R]\n[E H] [L] [P] [S X]\n",
          "delete_min removes C: a merge below the root");

    // delete_any of the root key and of keys in every position.
    for (char k : LETTERS) {
        RedBlackTree<char, int> e = build(letters(LETTERS));
        e.delete_any(k);
        check(e.is_valid() && !e.contains(k) && e.size() == 10,
              std::string("delete_any ") + k);
    }

    // The bank's question: [4, 1, 12, 7, 3, 5, 9, 13].
    RedBlackTree<int, int> q =
        build(std::vector<int>{4, 1, 12, 7, 3, 5, 9, 13});
    check(q.is_valid() && q.red_count() == 1,
          "the bank's eight keys leave one red link");
}

// The cases of the original demo and doctests, run on our tree.
static void test_reference_cases() {
    std::cout << "the reference demo and test cases\n";
    RedBlackTree<char, int> rbt;
    const std::string keys = "TEXARCHM";
    for (int i = 0; i < 8; i++) {
        rbt.put(keys[i], i + 1);
    }
    check(rbt.get('R') == 5 && rbt.get('M') == 8 && rbt.get('X') == 3,
          "values of R, M and X");
    check(rbt.find_min() == 'A', "min before");
    rbt.delete_min();
    check(rbt.find_min() == 'C', "min after one delete_min");
    rbt.delete_min();
    check(rbt.find_min() == 'E' && rbt.size() == 6,
          "min and size after two delete_min");
    rbt.delete_any('H');
    check(rbt.get('H') == 0 && rbt.size() == 5 && rbt.is_valid(),
          "after delete_any('H')");

    RedBlackTree<int, std::string> s{{10, "ten"}, {5, "five"},
        {15, "fifteen"}, {3, "three"}, {7, "seven"}, {9, "nine"}};
    s.delete_any(5);
    check(s.get(5) == "" && s.find_min() == 3 && s.is_valid(),
          "delete_any(5)");
    check(s.get(10) == "ten" && s.get(42) == "", "get hit and miss");
}

static void test_edge_cases() {
    std::cout << "empty trees and missing keys\n";
    RedBlackTree<int, int> t;
    bool threw = false;
    try { t.find_min(); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "find_min on an empty tree throws");
    threw = false;
    try { t.delete_min(); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "delete_min on an empty tree throws");
    t.delete_any(3);
    check(t.size() == 0 && t.is_valid(), "delete_any on an empty tree");

    t.put(1, 10);
    t.delete_any(1);
    check(t.size() == 0 && t.height() == -1, "deleting the only key");
    t.put(1, 10);
    t.delete_min();
    check(t.size() == 0 && t.is_valid(), "delete_min of the only key");

    for (int k = 0; k < 20; k += 2) {
        t.put(k, k);
    }
    t.delete_any(7);
    t.delete_any(-1);
    t.delete_any(100);
    check(t.size() == 10 && t.is_valid(), "missing keys are ignored");
}

// Long random runs against std::map, with every rule checked
// after every operation.
static void test_random_runs() {
    std::cout << "random runs against std::map\n";
    std::mt19937 rng(15);
    long ops = 0;
    bool all_valid = true;
    bool all_agree = true;
    for (int run = 0; run < 200; run++) {
        RedBlackTree<int, int> t;
        std::map<int, int> m;
        int range = 1 + static_cast<int>(rng() % 400);
        int steps = 1 + static_cast<int>(rng() % 600);
        for (int s = 0; s < steps; s++) {
            int k = static_cast<int>(rng() % range);
            int op = static_cast<int>(rng() % 10);
            if (op < 5) {
                t.put(k, s);
                m[k] = s;
            } else if (op < 8) {
                t.delete_any(k);
                m.erase(k);
            } else if (!m.empty()) {
                t.delete_min();
                m.erase(m.begin());
            }
            ops++;
            if (!t.is_valid()) all_valid = false;
            if (t.size() != static_cast<int>(m.size())) all_agree = false;
            auto it = m.find(k);
            if (t.contains(k) != (it != m.end())) all_agree = false;
            if (it != m.end() && t.get(k) != it->second) all_agree = false;
            if (!m.empty() && t.find_min() != m.begin()->first)
                all_agree = false;
        }
        // Empty the tree completely, one key at a time.
        std::vector<int> left;
        for (const auto& kv : m) left.push_back(kv.first);
        std::shuffle(left.begin(), left.end(), rng);
        for (int k : left) {
            t.delete_any(k);
            if (!t.is_valid()) all_valid = false;
        }
        if (t.size() != 0) all_agree = false;
    }
    check(all_valid, "valid after every operation");
    check(all_agree, "agrees with std::map after every operation");
    std::cout << "    " << ops << " random operations\n";
}

// Insertion builds exactly the 2-3 tree of Chapter 14.
static void test_same_as_23_tree() {
    std::cout << "insertion builds the 2-3 tree of Chapter 14\n";
    std::mt19937 rng(14);
    bool same = true;
    for (int run = 0; run < 300; run++) {
        int n = 1 + static_cast<int>(rng() % 300);
        RedBlackTree<int, int> t;
        ch14::TwoThreeTree<int, int> u;
        for (int i = 0; i < n; i++) {
            int k = static_cast<int>(rng() % 1000);
            t.put(k, i);
            u.put(k, i);
            if (t.levels() != u.levels()) same = false;
        }
    }
    check(same, "the same 2-3 tree after every random insertion");
    RedBlackTree<int, int> t;
    ch14::TwoThreeTree<int, int> u;
    for (int k = 1; k <= 1000; k++) {
        t.put(k, k);
        u.put(k, k);
        if (t.levels() != u.levels()) same = false;
    }
    check(same, "the same 2-3 tree for 1 to 1000 in increasing order");
    RedBlackTree<char, int> l = build(letters(LETTERS));
    check(l.levels() == LETTERS_TREE, "and for the letters");
}

// Proposition 15.4: height at most 2 lg(N + 1) - 1, and never
// less than floor(lg N).
static void test_heights() {
    std::cout << "heights against Proposition 15.4\n";
    std::mt19937 rng(3);
    bool ok = true;
    RedBlackTree<int, int> inc;
    std::vector<int> keys;
    for (int n = 1; n <= 3000; n++) keys.push_back(n);
    std::shuffle(keys.begin(), keys.end(), rng);
    RedBlackTree<int, int> rnd;
    for (int n = 1; n <= 3000; n++) {
        inc.put(n, n);
        rnd.put(keys[n - 1], n);
        for (const RedBlackTree<int, int>* t : {&inc, &rnd}) {
            int h = t->height();
            double upper = 2 * std::log2(n + 1.0) - 1;
            int lower = static_cast<int>(std::floor(std::log2(n)));
            if (h > upper + 1e-9 || h < lower) ok = false;
        }
    }
    check(ok, "every height within the bounds, N = 1 to 3000");

    // Keys in increasing order give the shortest possible tree, of
    // height floor(lg N), for every N (Table 15.1, Exercise 12).
    RedBlackTree<int, int> up;
    bool shortest = true;
    for (int n = 1; n <= 3000; n++) {
        up.put(n, n);
        int least = static_cast<int>(std::floor(std::log2(n)));
        if (up.height() != least) shortest = false;
    }
    check(shortest, "increasing order: height floor(lg N), N = 1 to 3000");
}

static void test_rule_of_five() {
    std::cout << "copies and moves\n";
    RedBlackTree<char, int> a = build(letters(LETTERS));
    RedBlackTree<char, int> b(a);
    b.delete_any('M');
    b.put('Z', 1);
    check(a.levels() == LETTERS_TREE && a.is_valid(),
          "a copy is independent of the original");
    check(b.is_valid() && b.size() == 11 && !b.contains('M'),
          "the copy keeps its colours");
    RedBlackTree<char, int> c;
    c = a;
    c = c;
    check(c.levels() == LETTERS_TREE && c.is_valid(), "copy assignment");
    RedBlackTree<char, int> d(std::move(c));
    check(d.levels() == LETTERS_TREE && c.size() == 0, "move constructor");
    RedBlackTree<char, int> e;
    e = std::move(d);
    check(e.levels() == LETTERS_TREE && d.size() == 0, "move assignment");
    d.put('Q', 1);
    check(d.size() == 1 && d.is_valid(), "a moved-from tree can be reused");
}

int main() {
    test_examples();
    test_reference_cases();
    test_edge_cases();
    test_random_runs();
    test_same_as_23_tree();
    test_heights();
    test_rule_of_five();
    std::cout << checks - failures << " of " << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
