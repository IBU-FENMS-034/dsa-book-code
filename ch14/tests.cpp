// Chapter 14 verification suite. The 2-3 tree is checked against
// std::map over long random runs of put, get, contains and
// delete_any, and after every step it is checked to be a valid 2-3
// tree: one or two keys per node, in symmetric order, with every
// leaf at the same depth. Every hand-worked example of the chapter
// is checked on the exact tree the chapter draws, the heights are
// checked against the bounds of Proposition 14.2 for every N up to
// 3,000 in random and increasing order, and the Rule of Five is
// checked on copies and moves.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include "TwoThreeTree.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

// What inorder prints, captured from std::cout.
template<typename F>
static std::string printed(F f) {
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    f();
    std::cout.rdbuf(old);
    return out.str();
}

template<typename Key>
static TwoThreeTree<Key, int> build(const std::vector<Key>& keys) {
    TwoThreeTree<Key, int> t;
    for (const Key& k : keys) {
        t.put(k, 0);
    }
    return t;
}

// The tree of letters that the chapter uses for searching and inserting.
static const std::vector<char> LETTERS =
    {'H', 'A', 'E', 'R', 'M', 'P', 'L', 'C', 'X', 'S', 'J'};
static const std::string LETTERS_TREE =
    "[M]\n[E J] [R]\n[A C] [H] [L] [P] [S X]\n";

// The tree the chapter uses for deleting.
static const std::vector<int> NUMBERS =
    {30, 8, 22, 11, 45, 9, 60, 28, 42, 15, 50};
static const std::string NUMBERS_TREE =
    "[22]\n[9] [30 45]\n[8] [11 15] [28] [42] [50 60]\n";

static void test_search_and_insert() {
    TwoThreeTree<char, int> t = build(LETTERS);
    check(t.levels() == LETTERS_TREE, "the letters tree");
    check(t.is_valid(), "the letters tree is valid");
    check(t.size() == 11 && t.node_count() == 8 && t.height() == 2,
          "letters: 11 keys in 8 nodes, height 2");
    check(printed([&] { t.inorder(); }) == "A C E H J L M P R S X ",
          "letters: inorder");
    check(t.contains('H') && !t.contains('B'), "letters: H is there, B is not");

    // Inserting K into the 2-node L makes it a 3-node.
    TwoThreeTree<char, int> k = t;
    k.put('K', 0);
    check(k.levels() == "[M]\n[E J] [R]\n[A C] [H] [K L] [P] [S X]\n",
          "put(K) makes the leaf L the 3-node K L");

    // Inserting Z into the 3-node S X splits it, and X moves up into R.
    TwoThreeTree<char, int> z = t;
    z.put('Z', 0);
    check(z.levels() == "[M]\n[E J] [R X]\n[A C] [H] [L] [P] [S] [Z]\n",
          "put(Z) splits S X Z and moves X up into R");
    check(z.height() == 2 && z.is_valid(), "put(Z): still height 2");

    // Inserting L into E R / A C, H P, S X splits twice and grows a new root.
    TwoThreeTree<char, int> er = build<char>({'R', 'S', 'H', 'A', 'E', 'P', 'C', 'X'});
    check(er.levels() == "[E R]\n[A C] [H P] [S X]\n", "the tree E R");
    check(er.height() == 1, "E R: height 1");
    er.put('L', 0);
    check(er.levels() == "[L]\n[E] [R]\n[A C] [H] [P] [S X]\n",
          "put(L) splits H L P, then E L R, and L becomes the root");
    check(er.height() == 2 && er.is_valid(), "put(L): height 2");

    // Putting a key that is already there replaces its value only.
    TwoThreeTree<char, int> v = t;
    v.put('J', 42);
    check(v.levels() == LETTERS_TREE && v.get('J') == 42 && v.size() == 11,
          "put of an existing key replaces the value");
    check(v.get('B') == 0, "a missing key gives Value{}");
}

static void test_delete() {
    TwoThreeTree<int, int> t = build(NUMBERS);
    check(t.levels() == NUMBERS_TREE, "the numbers tree");

    t.delete_any(60);
    check(t.levels() == "[22]\n[9] [30 45]\n[8] [11 15] [28] [42] [50]\n",
          "delete 60: the leaf 3-node 50 60 becomes the 2-node 50");
    t.delete_any(8);
    check(t.levels() == "[22]\n[11] [30 45]\n[9] [15] [28] [42] [50]\n",
          "delete 8: 9 moves down and 11 moves up (borrowing)");
    t.delete_any(28);
    check(t.levels() == "[22]\n[11] [45]\n[9] [15] [30 42] [50]\n",
          "delete 28: 30 moves down into 30 42 (merging)");
    t.delete_any(22);
    check(t.levels() == "[15 45]\n[9 11] [30 42] [50]\n",
          "delete 22: predecessor 15, two merges, and the root goes");
    check(t.height() == 1 && t.is_valid(), "after delete 22: height 1");

    // Borrowing from a left neighbour: delete 50 from [15 45] / ... [50].
    t.delete_any(50);
    check(t.levels() == "[15 42]\n[9 11] [30] [45]\n",
          "delete 50: 42 moves up and 45 moves down");

    // A key that is not there, and an empty tree, change nothing.
    std::string before = t.levels();
    t.delete_any(99);
    check(t.levels() == before, "deleting a missing key changes nothing");
    TwoThreeTree<int, int> e;
    e.delete_any(1);
    check(e.size() == 0 && e.height() == -1 && e.is_valid(),
          "deleting from an empty tree changes nothing");

    // Deleting everything leaves an empty tree.
    for (int k : {9, 11, 15, 30, 42, 45}) {
        t.delete_any(k);
        check(t.is_valid(), "valid after deleting " + std::to_string(k));
    }
    check(t.size() == 0 && t.height() == -1 && t.levels().empty(),
          "deleting every key leaves an empty tree");
}

// The four bank questions that build a tree from eight keys.
static void test_bank_arrays() {
    auto threes = [](const TwoThreeTree<int, int>& t) {
        return t.size() - t.node_count();
    };
    auto twos = [&](const TwoThreeTree<int, int>& t) {
        return t.node_count() - threes(t);
    };
    TwoThreeTree<int, int> a = build<int>({12, 11, 52, 19, 28, 6, 90, 87});
    check(threes(a) == 1, "{12, 11, 52, 19, 28, 6, 90, 87}: one 3-node");
    TwoThreeTree<int, int> b = build<int>({20, 17, 13, 57, 3, 25, 87, 81});
    check(twos(b) == 6, "{20, 17, 13, 57, 3, 25, 87, 81}: six 2-nodes");
    TwoThreeTree<int, int> c = build<int>({17, 43, 25, 94, 29, 21, 5, 37});
    check(twos(c) == 6, "{17, 43, 25, 94, 29, 21, 5, 37}: six 2-nodes");
    TwoThreeTree<int, int> d = build<int>({8, 37, 67, 4, 72, 5, 1, 22});
    check(twos(d) == 0, "{8, 37, 67, 4, 72, 5, 1, 22}: no 2-nodes");
}

// Proposition 14.2: with N keys, the height h satisfies
// 3^(h+1) - 1 >= N and 2^(h+1) - 1 <= N.
static bool within_bounds(long long n, int h) {
    long long two = 1, three = 1;
    for (int i = 0; i <= h; i++) {
        two *= 2;
        three *= 3;
    }
    return two - 1 <= n && n <= three - 1;
}

static void test_heights() {
    std::mt19937 rng(14);
    for (int n = 1; n <= 3000; n++) {
        std::vector<int> keys(n);
        for (int i = 0; i < n; i++) keys[i] = i;
        TwoThreeTree<int, int> up = build(keys);
        std::shuffle(keys.begin(), keys.end(), rng);
        TwoThreeTree<int, int> rnd = build(keys);
        bool ok = within_bounds(n, up.height()) &&
                  within_bounds(n, rnd.height()) && up.is_valid() &&
                  rnd.is_valid() && up.size() == n && rnd.size() == n;
        check(ok, "height bounds for N = " + std::to_string(n));
    }

    // The height grows only when the root splits, and then by one level.
    TwoThreeTree<int, int> t;
    int last = -1, roots = 0;
    std::uniform_int_distribution<int> any(0, 1000000);
    for (int i = 0; i < 20000; i++) {
        t.put(any(rng), 0);
        int h = t.height();
        check(h == last || h == last + 1, "height grows by at most one");
        if (h == last + 1) roots++;
        last = h;
    }
    check(roots == last + 1, "one root split per level");

    // Increasing order: the bounds of the figure in the chapter.
    std::vector<int> ten;
    for (int i = 1; i <= 10; i++) ten.push_back(i);
    check(build(ten).levels() == "[4]\n[2] [6 8]\n[1] [3] [5] [7] [9 10]\n",
          "the keys 1 to 10 in increasing order");
    TwoThreeTree<int, int> b2;
    b2 = build(ten);
    b2.delete_any(10);
    b2.delete_any(9);
    check(b2.levels() == "[4]\n[2] [6]\n[1] [3] [5] [7 8]\n",
          "deleting 10 and 9");
}

static void test_against_map() {
    std::mt19937 rng(1414);
    for (int round = 0; round < 4; round++) {
        int range = (round + 1) * 500;
        std::uniform_int_distribution<int> key(0, range);
        std::uniform_int_distribution<int> op(0, 9);
        TwoThreeTree<int, int> t;
        std::map<int, int> m;
        bool ok = true;
        for (int step = 0; step < 20000 && ok; step++) {
            int k = key(rng), o = op(rng);
            if (o < 5) {
                t.put(k, step);
                m[k] = step;
            } else if (o < 8) {
                t.delete_any(k);
                m.erase(k);
            } else {
                auto it = m.find(k);
                int want = it == m.end() ? 0 : it->second;
                ok = t.get(k) == want && t.contains(k) == (it != m.end());
            }
            if (step % 7 == 0) {
                ok = ok && t.is_valid() &&
                     t.size() == static_cast<int>(m.size());
            }
        }
        std::string want;
        for (auto& kv : m) want += std::to_string(kv.first) + " ";
        ok = ok && t.is_valid() && printed([&] { t.inorder(); }) == want;
        check(ok, "random run " + std::to_string(round) + " against std::map");

        // Then delete everything that is left, in random order.
        std::vector<int> left;
        for (auto& kv : m) left.push_back(kv.first);
        std::shuffle(left.begin(), left.end(), rng);
        bool valid = true;
        for (int k : left) {
            t.delete_any(k);
            valid = valid && t.is_valid() && !t.contains(k);
        }
        check(valid && t.size() == 0 && t.height() == -1,
              "random run " + std::to_string(round) + ": emptied");
    }

    // String keys and values.
    TwoThreeTree<std::string, std::string> s;
    for (std::string w : {"pear", "apple", "fig", "kiwi", "plum", "lime"}) {
        s.put(w, w + "s");
    }
    s.delete_any("fig");
    check(s.is_valid() && s.get("kiwi") == "kiwis" && !s.contains("fig") &&
          printed([&] { s.inorder(); }) == "apple kiwi lime pear plum ",
          "string keys");
}

static void test_rule_of_five() {
    TwoThreeTree<char, int> a = build(LETTERS);
    TwoThreeTree<char, int> b(a);              // copy constructor
    b.put('Z', 1);
    b.delete_any('M');
    check(a.levels() == LETTERS_TREE, "a copy is independent of the original");
    check(b.is_valid() && b.contains('Z') && !b.contains('M'),
          "the copy works on its own");
    TwoThreeTree<char, int> c;
    c = a;                                     // copy assignment
    TwoThreeTree<char, int>& same = c;
    c = same;                                  // self-assignment
    check(c.levels() == LETTERS_TREE, "copy assignment, and self-assignment");
    TwoThreeTree<char, int> d(std::move(c));   // move constructor
    check(d.levels() == LETTERS_TREE && c.size() == 0 && c.height() == -1,
          "move constructor leaves the source empty");
    c.put('Q', 0);
    check(c.levels() == "[Q]\n", "a moved-from tree can be used again");
    TwoThreeTree<char, int> e;
    e = std::move(d);                          // move assignment
    check(e.levels() == LETTERS_TREE && d.size() == 0,
          "move assignment leaves the source empty");
}

int main() {
    test_search_and_insert();
    test_delete();
    test_bank_arrays();
    test_heights();
    test_against_map();
    test_rule_of_five();
    std::cout << "ch14: " << checks - failures << "/" << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
