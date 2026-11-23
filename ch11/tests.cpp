// Chapter 11 verification suite. Level order is checked against a reference
// built on std::queue, on complete trees of every size up to 1,000 and on
// random shapes; the claim that level order on a complete tree is the order of
// its array is checked on every one of those sizes; the queue trace printed in
// the chapter is checked step by step; and the facts the chapter states about
// knockout tournaments are checked by playing them.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <random>
#include <algorithm>
#include "BinaryTree.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

// A key that counts how many copies of itself are alive, so that a leak in
// destroy() shows up as a count above zero.
struct Tracked {
    int v{0};
    static int alive;
    Tracked() { alive++; }
    explicit Tracked(int x) : v(x) { alive++; }
    Tracked(const Tracked& o) : v(o.v) { alive++; }
    Tracked& operator=(const Tracked& o) = default;
    ~Tracked() { alive--; }
};
int Tracked::alive = 0;

// The same traversal written with the standard library's queue, as a
// reference that shares no code with the one under test.
template<typename Data>
static std::vector<Data> reference(TreeNode<Data>* root) {
    std::vector<Data> out;
    std::queue<TreeNode<Data>*> q;
    if (root) {
        q.push(root);
    }
    while (!q.empty()) {
        TreeNode<Data>* n = q.front();
        q.pop();
        out.push_back(n->key);
        if (n->left) {
            q.push(n->left);
        }
        if (n->right) {
            q.push(n->right);
        }
    }
    return out;
}

// A random binary tree of len nodes: each new node hangs from a random node
// that still has a free side.
static TreeNode<int>* random_tree(int len, std::mt19937& rng) {
    if (len < 1) {
        return nullptr;
    }
    std::vector<TreeNode<int>*> nodes{new TreeNode<int>(0)};
    for (int i = 1; i < len; i++) {
        while (true) {
            TreeNode<int>* p = nodes[rng() % nodes.size()];
            TreeNode<int>*& side = (rng() % 2) ? p->left : p->right;
            if (side == nullptr) {
                side = new TreeNode<int>(i);
                nodes.push_back(side);
                break;
            }
        }
    }
    return nodes[0];
}

int main() {
    std::cout << "Chapter 11 verification suite\n\n";
    std::mt19937 rng(1111);

    // --------------------------- level order is the array order -----------
    {
        bool ok = true;
        for (int len = 0; len <= 1000; len++) {
            std::vector<int> arr(len);
            for (int& x : arr) {
                x = (int) (rng() % 100000);
            }
            TreeNode<int>* root = BinaryTree::from_array(arr.data(), len);
            ok = ok && BinaryTree::level_order(root) == arr;
            ok = ok && reference(root) == arr;
            BinaryTree::destroy(root);
        }
        check(ok, "complete trees of 0 to 1,000 nodes: level order = array");
    }

    // ------------------------------------- the shape from_array builds ----
    {
        int arr[] = {90, 76, 85, 44, 70, 63, 22, 13, 38, 51};
        TreeNode<int>* root = BinaryTree::from_array(arr, 10);
        check(root->key == 90 && root->left->key == 76 &&
              root->right->key == 85, "positions 1, 2 and 3");
        TreeNode<int>* p4 = root->left->left;
        check(p4->key == 44 && p4->left->key == 13 && p4->right->key == 38,
              "position 4 has children 8 and 9");
        TreeNode<int>* p5 = root->left->right;
        check(p5->key == 70 && p5->left->key == 51 && p5->right == nullptr,
              "position 5 has only a left child");
        BinaryTree::destroy(root);
    }

    // ---------------------------------- random shapes, against std::queue --
    {
        bool ok = true;
        for (int round = 0; round < 300; round++) {
            int len = (int) (rng() % 200);
            TreeNode<int>* root = random_tree(len, rng);
            std::vector<int> got = BinaryTree::level_order(root);
            ok = ok && got == reference(root) && (int) got.size() == len;
            BinaryTree::destroy(root);
        }
        check(ok, "random trees: same order as std::queue, every node once");

        // A chain of right children: one node per level.
        TreeNode<int>* chain = new TreeNode<int>(1);
        TreeNode<int>* end = chain;
        for (int i = 2; i <= 50; i++) {
            end->right = new TreeNode<int>(i);
            end = end->right;
        }
        std::vector<int> want(50);
        for (int i = 0; i < 50; i++) {
            want[i] = i + 1;
        }
        check(BinaryTree::level_order(chain) == want, "a chain, top to bottom");
        BinaryTree::destroy(chain);
        check(BinaryTree::level_order<int>(nullptr).empty(), "the empty tree");
    }

    // ----------------------------------------------- the expression tree --
    {
        auto* times = new TreeNode<std::string>("*");
        times->left = new TreeNode<std::string>("+");
        times->right = new TreeNode<std::string>("2");
        times->left->left = new TreeNode<std::string>("3");
        times->left->right = new TreeNode<std::string>("4");
        check((BinaryTree::level_order(times) ==
               std::vector<std::string>{"*", "+", "2", "3", "4"}),
              "(3 + 4) * 2 in level order");
        BinaryTree::destroy(times);
    }

    // ------------------------- the queue trace of the chapter's figure ----
    // After each node is visited and its children enqueued, the queue holds
    // exactly these keys, front first.
    {
        int arr[] = {90, 76, 85, 44, 70, 63, 22, 13, 38, 51};
        TreeNode<int>* root = BinaryTree::from_array(arr, 10);
        std::vector<std::vector<int>> want = {
            {76, 85}, {85, 44, 70}, {44, 70, 63, 22}, {70, 63, 22, 13, 38},
            {63, 22, 13, 38, 51}, {22, 13, 38, 51}, {13, 38, 51}, {38, 51},
            {51}, {}};
        std::vector<std::vector<int>> got;
        std::queue<TreeNode<int>*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode<int>* n = q.front();
            q.pop();
            if (n->left) {
                q.push(n->left);
            }
            if (n->right) {
                q.push(n->right);
            }
            std::vector<int> now;
            std::queue<TreeNode<int>*> copy = q;
            while (!copy.empty()) {
                now.push_back(copy.front()->key);
                copy.pop();
            }
            got.push_back(now);
        }
        check(got == want, "the queue after each of the ten visits");
        BinaryTree::destroy(root);
    }

    // ------------------------------------------------- nothing leaks ------
    {
        std::vector<Tracked> keys;
        for (int i = 0; i < 500; i++) {
            keys.emplace_back(i);
        }
        int before = Tracked::alive;
        TreeNode<Tracked>* root = BinaryTree::from_array(keys.data(), 500);
        check(Tracked::alive == before + 500, "500 nodes, 500 more keys");
        BinaryTree::destroy(root);
        check(Tracked::alive == before, "destroy frees every node");
    }

    // ---------------------------------------- knockout tournaments --------
    // 2^k players: the bracket is a perfect tree with 2^k leaves, 2^k - 1
    // matches and k rounds. If the stronger player always wins, the champion
    // is the strongest, and the second strongest is one of the k players the
    // champion beat.
    {
        bool ok = true;
        for (int k = 0; k <= 12; k++) {
            int players = 1 << k;
            int n = 2 * players - 1;           // matches + players
            std::vector<int> pos(n + 1);
            // Distinct strengths in a random order.
            for (int i = 0; i < players; i++) {
                pos[players + i] = i;
            }
            std::shuffle(pos.begin() + players, pos.end(), rng);
            int matches = 0;
            for (int p = players - 1; p >= 1; p--) {
                pos[p] = std::max(pos[2 * p], pos[2 * p + 1]);
                matches++;
            }
            std::vector<int> strengths(pos.begin() + players, pos.end());
            std::sort(strengths.rbegin(), strengths.rend());
            ok = ok && matches == players - 1;
            ok = ok && pos[1] == strengths[0];

            // The rounds: the depth of the leaves.
            int rounds = 0;
            for (int p = players; p > 1; p /= 2) {
                rounds++;
            }
            ok = ok && rounds == k;

            if (players >= 2) {
                // Walk down the champion's path and collect whom they beat.
                std::vector<int> beaten;
                int p = 1;
                while (p < players) {
                    int win = pos[2 * p] == pos[p] ? 2 * p : 2 * p + 1;
                    beaten.push_back(pos[win ^ 1]);
                    p = win;
                }
                ok = ok && (int) beaten.size() == k;
                ok = ok && std::find(beaten.begin(), beaten.end(),
                                     strengths[1]) != beaten.end();
            }
        }
        check(ok, "knockouts of 1 to 4,096 players");
    }

    std::cout << "\n";
    if (failures == 0) {
        std::cout << "Chapter 11 verification suite: all " << checks
                  << " checks pass\n";
    } else {
        std::cout << failures << " of " << checks << " checks failed\n";
    }
    return failures == 0 ? 0 : 1;
}
