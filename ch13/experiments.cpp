// Chapter 13 experiments: the cost of a search in a binary search tree built
// from keys in random order. For each N, the keys 0 to N - 1 are shuffled and
// put into an empty tree, and then every key is searched for once. A search
// examines one node per level it passes through, and get makes exactly one <
// comparison at each node it examines, so counting the < comparisons counts
// the nodes. Prints Table 13.1.
//
// The second experiment keeps a tree of 1,000 keys and then deletes a random
// key with Hibbard deletion and inserts a new random key, over and over, and
// measures the same cost after every so many of these updates. Prints
// Table 13.2.
//
//   c++ -std=c++17 -O2 -o experiments experiments.cpp && ./experiments
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
#include "BinarySearchTree.h"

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

int main() {
    const int TRIALS = 20;
    std::mt19937 rng(13);
    std::printf("%10s %12s %12s %10s %10s\n", "N", "nodes/search", "expected",
                "height", "lg N");
    for (int n = 1000; n <= 1000000; n *= 10) {
        double nodes = 0, height = 0;
        for (int t = 0; t < TRIALS; t++) {
            std::vector<int> keys(n);
            for (int i = 0; i < n; i++) keys[i] = i;
            std::shuffle(keys.begin(), keys.end(), rng);
            BinarySearchTree<Counted, int> tree;
            for (int k : keys) tree.put(Counted{k}, k);
            Counted::compares = 0;
            for (int i = 0; i < n; i++) tree.get(Counted{i});
            nodes += static_cast<double>(Counted::compares) / n;
            height += tree.height();
        }
        nodes /= TRIALS;
        height /= TRIALS;
        // The exact expected value for random order is 2(1 + 1/N)H_N - 3.
        double h = 0;
        for (int i = 1; i <= n; i++) h += 1.0 / i;
        double exact = 2.0 * (1.0 + 1.0 / n) * h - 3.0;
        std::printf("%10d %12.2f %12.2f %10.1f %10.1f\n", n, nodes, exact, height,
                    std::log2(n));
    }

    // Table 13.2: random deletions and insertions on a tree of 1,000 keys.
    const int N = 1000;
    std::printf("\n%12s %12s %10s\n", "updates", "nodes/search", "height");
    double rows[6] = {0, 0, 0, 0, 0, 0}, heights[6] = {0, 0, 0, 0, 0, 0};
    const long long marks[6] = {0, 1000, 10000, 100000, 1000000, 10000000};
    const int RUNS = 10;
    std::uniform_int_distribution<int> any(0, 1000000000);
    for (int run = 0; run < RUNS; run++) {
        BinarySearchTree<Counted, int> tree;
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
    return 0;
}
