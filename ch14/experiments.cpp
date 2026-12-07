// Chapter 14 experiments.
//
// The first experiment builds a binary search tree (Chapter 13's) and
// a 2-3 tree from the same 10,000 keys, arriving in six different
// orders, and prints the height of each tree and the share of the keys
// that the 2-3 tree keeps in 3-nodes. Prints Table 14.1.
//
// The second experiment builds 2-3 trees from N keys in random order
// and in increasing order, for N from 1,000 to 1,000,000, and then
// searches for every key once. It prints the height next to the
// smallest and largest height that N keys allow, the share of the
// keys in 3-nodes, the number of keys that a successful search
// compares with on average, and the number of node splits per
// insertion. Prints Table 14.2 and the numbers quoted around it.
//
// get compares the search key with the keys of a node using > until
// one of them is not smaller, so counting the > comparisons counts the
// keys that a search compares with, which is the measure that Chapter
// 13 used for the binary search tree (one key per node).
//
//   c++ -std=c++17 -O2 -o experiments experiments.cpp && ./experiments
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <iostream>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
#include "TwoThreeTree.h"

// Chapter 13's tree also calls its node type Node, so it is put in a
// namespace of its own here. Its standard headers are included above,
// so that none of them ends up inside the namespace.
namespace ch13 {
#include "../ch13/BinarySearchTree.h"
}

struct Counted {
    int v{0};
    static long long compares;
};
long long Counted::compares = 0;

bool operator>(const Counted& a, const Counted& b) {
    Counted::compares++;
    return a.v > b.v;
}
bool operator<(const Counted& a, const Counted& b) { return a.v < b.v; }

// The keys 0 to n - 1 in one of the orders of Table 14.1.
static std::vector<int> keys_in_order(int n, int order, std::mt19937& rng) {
    std::vector<int> keys(n);
    for (int i = 0; i < n; i++) keys[i] = i;
    switch (order) {
    case 0:    // random
        std::shuffle(keys.begin(), keys.end(), rng);
        break;
    case 1:    // increasing
        break;
    case 2:    // decreasing
        std::reverse(keys.begin(), keys.end());
        break;
    case 3: {  // alternating: smallest, largest, next smallest, ...
        std::vector<int> alt;
        for (int lo = 0, hi = n - 1; lo <= hi; lo++, hi--) {
            alt.push_back(lo);
            if (lo != hi) alt.push_back(hi);
        }
        keys = alt;
        break;
    }
    case 4: {  // nearly sorted: increasing, then 1% of the keys swapped
        std::uniform_int_distribution<int> any(0, n - 1);
        for (int s = 0; s < n / 100; s++) std::swap(keys[any(rng)], keys[any(rng)]);
        break;
    }
    case 5: {  // middle first: the middle key, then the middles of the halves
        std::vector<int> mid;
        std::vector<std::pair<int, int>> todo{{0, n - 1}};
        for (size_t t = 0; t < todo.size(); t++) {   // level by level
            auto [lo, hi] = todo[t];
            if (lo > hi) continue;
            int m = lo + (hi - lo) / 2;
            mid.push_back(m);
            todo.push_back({lo, m - 1});
            todo.push_back({m + 1, hi});
        }
        keys = mid;
        break;
    }
    }
    return keys;
}

static void orders_table() {
    const int N = 10000, TRIALS = 20;
    const char* names[] = {"random", "increasing", "decreasing", "alternating",
                           "nearly sorted", "middle first"};
    std::mt19937 rng(14);
    std::printf("Table 14.1: N = %d\n", N);
    std::printf("%-14s %10s %10s %12s\n", "order", "BST", "2-3 tree", "in 3-nodes");
    for (int order = 0; order < 6; order++) {
        int trials = (order == 0 || order == 4) ? TRIALS : 1;
        double bst = 0, two3 = 0, share = 0;
        for (int t = 0; t < trials; t++) {
            std::vector<int> keys = keys_in_order(N, order, rng);
            ch13::BinarySearchTree<int, int> b;
            TwoThreeTree<int, int> tt;
            for (int k : keys) {
                b.put(k, k);
                tt.put(k, k);
            }
            bst += b.height();
            two3 += tt.height();
            share += 2.0 * (tt.size() - tt.node_count()) / tt.size();
        }
        std::printf("%-14s %10.1f %10.1f %11.1f%%\n", names[order], bst / trials,
                    two3 / trials, 100 * share / trials);
    }
    // The bounds for N keys: 2^(h+1) - 1 <= N <= 3^(h+1) - 1.
    std::printf("height bounds for N = %d: %d to %d\n\n", N,
                (int)std::ceil(std::log(N + 1.0) / std::log(3.0)) - 1,
                (int)std::floor(std::log2(N + 1.0)) - 1);
}

static void sizes_table() {
    const int TRIALS = 10;
    std::mt19937 rng(1414);
    std::printf("Table 14.2\n");
    std::printf("%9s %-10s %7s %7s %7s %9s %10s %8s %8s\n", "N", "order",
                "height", "least", "most", "3-nodes", "keys/srch", "lg N",
                "splits");
    for (int n = 1000; n <= 1000000; n *= 10) {
        int least = (int)std::ceil(std::log(n + 1.0) / std::log(3.0)) - 1;
        int most = (int)std::floor(std::log2(n + 1.0)) - 1;
        for (int order = 0; order < 2; order++) {
            int trials = order == 0 ? TRIALS : 1;
            double height = 0, share = 0, keys = 0, splits = 0;
            for (int t = 0; t < trials; t++) {
                std::vector<int> ks = keys_in_order(n, order, rng);
                TwoThreeTree<Counted, int> tree;
                for (int k : ks) tree.put(Counted{k}, k);
                int h = tree.height();
                int count = tree.node_count();
                height += h;
                share += 2.0 * (n - count) / n;
                // Every split makes one new node, and every root split one
                // more; the root split h times. So nodes = 1 + splits + h.
                splits += static_cast<double>(count - 1 - h) / n;
                Counted::compares = 0;
                for (int i = 0; i < n; i++) tree.get(Counted{i});
                keys += static_cast<double>(Counted::compares) / n;
            }
            std::printf("%9d %-10s %7.1f %7d %7d %8.1f%% %10.2f %8.1f %8.3f\n",
                        n, order == 0 ? "random" : "increasing", height / trials,
                        least, most, 100 * share / trials, keys / trials,
                        std::log2(n), splits / trials);
        }
    }
}

int main() {
    orders_table();
    sizes_table();
}
