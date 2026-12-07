// Chapter 15 experiments.
//
// The first experiment builds red-black trees from N keys in random
// order (ten orders for each N), in increasing order and in
// decreasing order, for N from 1,000 to 1,000,000, and then searches
// for every key once. It prints the height next to the largest
// height that Proposition 15.4 allows, the average number of nodes
// that a successful search examines, the share of the nodes that are
// red, and lg N. Prints Table 15.1.
//
// The second experiment is Chapter 13's experiment with deletions:
// it keeps a tree of 1,000 keys, then deletes a random key and
// inserts a new random key, over and over, and measures the nodes
// per search and the height after every so many of these updates.
// Prints Table 15.2.
//
// The third experiment times a million insertions, a million
// successful searches and a million deletions, in random order, for
// the binary search tree of Chapter 13, the 2-3 tree of Chapter 14,
// the red-black tree of this chapter and std::map, and then the
// same for keys in increasing order, without the binary search tree.
// Each time is the fastest of three runs. Prints Table 15.3.
//
// get makes exactly one < comparison at each node it examines, so
// counting the < comparisons counts the nodes, as in Chapter 13.
//
//   c++ -std=c++17 -O2 -o experiments experiments.cpp && ./experiments
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "RedBlackTree.h"

// The trees of Chapters 13 and 14 also call their node type Node, so
// each goes in a namespace of its own. Their standard headers are
// included above, so that none of them ends up inside a namespace.
namespace ch13 {
#include "../ch13/BinarySearchTree.h"
}
namespace ch14 {
#include "../ch14/TwoThreeTree.h"
}

struct Counted {
    int v{0};
    static long long compares;
};
long long Counted::compares = 0;

bool operator<(const Counted& a, const Counted& b) {
    Counted::compares++;
    return a.v < b.v;
}
bool operator>(const Counted& a, const Counted& b) { return a.v > b.v; }
bool operator==(const Counted& a, const Counted& b) { return a.v == b.v; }

static void sizes(std::mt19937& rng) {
    std::printf("%9s %-10s %7s %6s %13s %6s %6s\n", "N", "order", "height",
                "bound", "nodes/search", "red", "lg N");
    for (int n = 1000; n <= 1000000; n *= 10) {
        for (int order = 0; order < 3; order++) {
            int trials = order == 0 ? 10 : 1;
            double height = 0, nodes = 0, red = 0;
            for (int t = 0; t < trials; t++) {
                std::vector<int> keys(n);
                for (int i = 0; i < n; i++) keys[i] = i;
                if (order == 0) std::shuffle(keys.begin(), keys.end(), rng);
                if (order == 2) std::reverse(keys.begin(), keys.end());
                RedBlackTree<Counted, int> tree;
                for (int k : keys) tree.put(Counted{k}, k);
                Counted::compares = 0;
                for (int i = 0; i < n; i++) tree.get(Counted{i});
                nodes += static_cast<double>(Counted::compares) / n;
                height += tree.height();
                red += static_cast<double>(tree.red_count()) / n;
            }
            const char* names[] = {"random", "increasing", "decreasing"};
            std::printf("%9d %-10s %7.1f %6d %13.2f %5.1f%% %6.1f\n", n,
                        names[order], height / trials,
                        static_cast<int>(std::floor(2 * std::log2(n + 1.0) - 1)),
                        nodes / trials, 100 * red / trials, std::log2(n));
        }
    }
}

static void updates(std::mt19937& rng) {
    const int N = 1000;
    std::printf("\n%12s %12s %10s\n", "updates", "nodes/search", "height");
    double rows[6] = {0, 0, 0, 0, 0, 0}, heights[6] = {0, 0, 0, 0, 0, 0};
    const long long marks[6] = {0, 1000, 10000, 100000, 1000000, 10000000};
    const int RUNS = 10;
    std::uniform_int_distribution<int> any(0, 1000000000);
    for (int run = 0; run < RUNS; run++) {
        RedBlackTree<Counted, int> tree;
        std::vector<int> present;
        while (static_cast<int>(present.size()) < N) {
            int k = any(rng);
            if (!tree.contains(Counted{k})) {
                tree.put(Counted{k}, k);
                present.push_back(k);
            }
        }
        long long done = 0;
        for (int m = 0; m < 6; m++) {
            for (; done < marks[m]; done++) {
                std::uniform_int_distribution<int> pick(0, N - 1);
                int i = pick(rng);
                tree.delete_any(Counted{present[i]});
                int k;
                do {
                    k = any(rng);
                } while (tree.contains(Counted{k}));
                tree.put(Counted{k}, k);
                present[i] = k;
            }
            Counted::compares = 0;
            for (int k : present) tree.get(Counted{k});
            rows[m] += static_cast<double>(Counted::compares) / N;
            heights[m] += tree.height();
        }
    }
    for (int m = 0; m < 6; m++) {
        std::printf("%12lld %12.2f %10.1f\n", marks[m], rows[m] / RUNS,
                    heights[m] / RUNS);
    }
}

using Clock = std::chrono::steady_clock;

static double seconds(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double>(b - a).count();
}

// The fastest of three runs of put, get and delete, in seconds.
template<typename Tree>
static void time_tree(const char* name, const std::vector<int>& in,
                      const std::vector<int>& look,
                      const std::vector<int>& out) {
    double best[3] = {1e9, 1e9, 1e9};
    long long sum = 0;
    for (int run = 0; run < 3; run++) {
        Tree tree;
        auto t0 = Clock::now();
        for (int k : in) tree.put(k, k);
        auto t1 = Clock::now();
        for (int k : look) sum += tree.get(k);
        auto t2 = Clock::now();
        for (int k : out) tree.delete_any(k);
        auto t3 = Clock::now();
        best[0] = std::min(best[0], seconds(t0, t1));
        best[1] = std::min(best[1], seconds(t1, t2));
        best[2] = std::min(best[2], seconds(t2, t3));
    }
    std::printf("  %-14s put %6.3f s   get %6.3f s   delete %6.3f s  (%lld)\n",
                name, best[0], best[1], best[2], sum % 10);
}

// std::map with the same three operations.
struct StdMap {
    std::map<int, int> m;
    void put(int k, int v) { m[k] = v; }
    int get(int k) const {
        auto it = m.find(k);
        return it == m.end() ? 0 : it->second;
    }
    void delete_any(int k) { m.erase(k); }
};

static void times(std::mt19937& rng) {
    const int n = 1000000;
    std::vector<int> in(n), look(n), out(n);
    for (int i = 0; i < n; i++) in[i] = i;
    look = in;
    out = in;
    std::shuffle(in.begin(), in.end(), rng);
    std::shuffle(look.begin(), look.end(), rng);
    std::shuffle(out.begin(), out.end(), rng);
    std::printf("\na million keys in random order\n");
    time_tree<ch13::BinarySearchTree<int, int>>("BST", in, look, out);
    time_tree<ch14::TwoThreeTree<int, int>>("2-3 tree", in, look, out);
    time_tree<RedBlackTree<int, int>>("red-black", in, look, out);
    time_tree<StdMap>("std::map", in, look, out);

    for (int i = 0; i < n; i++) in[i] = i;
    std::printf("a million keys in increasing order\n");
    time_tree<ch14::TwoThreeTree<int, int>>("2-3 tree", in, look, out);
    time_tree<RedBlackTree<int, int>>("red-black", in, look, out);
    time_tree<StdMap>("std::map", in, look, out);
}

int main() {
    std::mt19937 rng(15);
    sizes(rng);
    updates(rng);
    times(rng);
    return 0;
}
