// Chapter 19 verification suite. The directed graph class,
// Dijkstra's algorithm, the Bellman-Ford algorithm and the
// Floyd-Warshall algorithm are checked on the files in this
// folder, with every output that the chapter quotes checked
// against its exact text, and on thousands of small random
// graphs against each other and against a search over every
// simple path. Graphs with negative weights but no negative
// cycle are made by giving every vertex a "height" p(v) and
// adding p(u) - p(v) to the weight of every edge u -> v,
// which changes the length of every cycle by nothing.
//
// Compile it with the classes of Chapter 16, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp
//       ../ch16/Edge.cpp ../ch16/EdgeWeightedGraph.cpp
//       EdgeWeightedDigraph.cpp ShortestPaths.cpp && ./tests
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../ch16/EdgeWeightedGraph.h"
#include "EdgeWeightedDigraph.h"
#include "ShortestPaths.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

static std::mt19937 rng(19);
using ShortestPaths::INF;
using Row = std::vector<double>;

static bool same(double a, double b) {
    return (a == INF && b == INF) || std::fabs(a - b) < 1e-9;
}

static bool same_row(const Row& a, const Row& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); i++) {
        if (!same(a[i], b[i])) {
            return false;
        }
    }
    return true;
}

// ------------------------------------------- slow reference --
// The shortest simple path from s to every vertex, by trying
// every simple path. Without a negative cycle, a shortest
// path can always be taken simple, so this is the answer.
static void all_paths(const EdgeWeightedDigraph& g, int u,
                      double len, std::vector<bool>& on,
                      Row& best) {
    best[u] = std::min(best[u], len);
    for (const Edge& e : g.get_adj(u)) {
        const int w = e.get_v();
        if (!on[w]) {
            on[w] = true;
            all_paths(g, w, len + e.get_weight(), on, best);
            on[w] = false;
        }
    }
}

static Row brute(const EdgeWeightedDigraph& g, int s) {
    Row best(g.get_V(), INF);
    std::vector<bool> on(g.get_V(), false);
    on[s] = true;
    all_paths(g, s, 0, on, best);
    return best;
}

// Is there a cycle of negative length? Try every simple
// cycle, by starting at each vertex and only going through
// larger vertices.
static bool cycle_from(const EdgeWeightedDigraph& g, int start,
                       int u, double len, std::vector<bool>& on) {
    for (const Edge& e : g.get_adj(u)) {
        const int w = e.get_v();
        if (w == start && len + e.get_weight() < 0) {
            return true;
        }
        if (w > start && !on[w]) {
            on[w] = true;
            if (cycle_from(g, start, w, len + e.get_weight(), on)) {
                return true;
            }
            on[w] = false;
        }
    }
    return false;
}

static bool brute_negative_cycle(const EdgeWeightedDigraph& g) {
    for (int s = 0; s < g.get_V(); s++) {
        std::vector<bool> on(g.get_V(), false);
        on[s] = true;
        if (cycle_from(g, s, s, 0, on)) {
            return true;
        }
    }
    return false;
}

static double path_length(const EdgeWeightedDigraph& g,
                          const std::vector<int>& path) {
    if (path.empty()) {
        return INF;         // no path at all
    }
    double len = 0;
    for (std::size_t i = 1; i < path.size(); i++) {
        double best = INF;
        for (const Edge& e : g.get_adj(path[i - 1])) {
            if (e.get_v() == path[i]) {
                best = std::min(best, e.get_weight());
            }
        }
        len += best;
    }
    return len;
}

// ------------------------------------------------ the class --
static void test_digraph() {
    EdgeWeightedDigraph g("floyd.txt");
    check(g.get_V() == 5 && g.get_E() == 10, "floyd.txt V and E");
    check(g.get_adj(3).size() == 2 &&
          g.get_adj(3)[0].get_v() == 2 &&
          g.get_adj(3)[0].get_weight() == 1, "edges at D");
    check(g.get_all_edges().size() == 10, "all edges once");
    EdgeWeightedGraph u("dijkstra.txt");
    EdgeWeightedDigraph d(u);
    check(d.get_V() == 5 && d.get_E() == 14,
          "an undirected graph gives two directed edges per edge");
    bool threw = false;
    try {
        g.add_edge(0, 5, 1);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    check(threw, "add_edge checks its vertices");
    threw = false;
    try {
        EdgeWeightedDigraph bad("no-such-file.txt");
    } catch (const std::runtime_error&) {
        threw = true;
    }
    check(threw, "a missing file throws");
    EdgeWeightedDigraph copy = g;
    copy.add_edge(0, 0, 1);
    check(copy.get_E() == 11 && g.get_E() == 10,
          "a copy is independent");
}

// ------------------------------------------------ the demos --
static void test_dijkstra_demo() {
    EdgeWeightedDigraph g{EdgeWeightedGraph("dijkstra.txt")};
    std::ostringstream os;
    ShortestPaths::Paths p =
        ShortestPaths::dijkstra(g, 0, &os, "ABCDE");
    check(os.str() ==
          "visit A, distance 0\n"
          "  B: 0 + 6 = 6 < inf, update\n"
          "  D: 0 + 1 = 1 < inf, update\n"
          "visit D, distance 1\n"
          "  B: 1 + 2 = 3 < 6, update\n"
          "  E: 1 + 1 = 2 < inf, update\n"
          "visit E, distance 2\n"
          "  B: 2 + 2 = 4 is not < 3\n"
          "  C: 2 + 5 = 7 < inf, update\n"
          "visit B, distance 3\n"
          "  C: 3 + 5 = 8 is not < 7\n"
          "visit C, distance 7\n", "Dijkstra's trace");
    check(same_row(p.dist, Row{0, 3, 7, 1, 2}),
          "distances A 0, B 3, C 7, D 1, E 2");
    check(p.prev == std::vector<int>{-1, 3, 4, 0, 3},
          "previous vertices -, D, E, A, D");
    check(ShortestPaths::path_to(p, 0, 2) ==
          std::vector<int>{0, 3, 4, 2}, "A -> D -> E -> C");
}

static void test_negative_demo() {
    EdgeWeightedDigraph g("negative.txt");
    std::ostringstream os;
    ShortestPaths::Paths p =
        ShortestPaths::dijkstra(g, 0, &os, "ABCD");
    check(os.str() ==
          "visit A, distance 0\n"
          "  B: 0 + 5 = 5 < inf, update\n"
          "  C: 0 + 6 = 6 < inf, update\n"
          "visit B, distance 5\n"
          "  D: 5 + 2 = 7 < inf, update\n"
          "visit C, distance 6\n"
          "  B: 6 + (-3) = 3 < 5, but B is visited\n"
          "visit D, distance 7\n", "Dijkstra fails on negative.txt");
    check(same_row(p.dist, Row{0, 5, 6, 7}), "Dijkstra: 0 5 6 7");
    bool neg = true;
    ShortestPaths::Paths b = ShortestPaths::bellman_ford(g, 0, neg);
    check(!neg, "no negative cycle in negative.txt");
    check(same_row(b.dist, Row{0, 3, 6, 5}),
          "Bellman-Ford: 0 3 6 5");
    check(same_row(b.dist, brute(g, 0)), "and that is the truth");
    check(ShortestPaths::path_to(b, 0, 3) ==
          std::vector<int>{0, 2, 1, 3}, "A -> C -> B -> D");
}

static void test_floyd_demo() {
    EdgeWeightedDigraph g("floyd.txt");
    std::ostringstream os;
    ShortestPaths::AllPairs all =
        ShortestPaths::floyd_warshall(g, &os, "ABCDE");
    const std::string after_a =
        "through A:\n"
        "      A   B   C   D   E\n"
        "A     0   4 inf   5 inf\n"
        "B   inf   0   1 inf   6\n"
        "C     2   6   0   3 inf\n"
        "D   inf inf   1   0   2\n"
        "E     1   5 inf   4   0\n";
    check(os.str().compare(0, after_a.size(), after_a) == 0,
          "the matrix after A");
    const std::vector<Row> final_rows{{0, 4, 5, 5, 7},
                                      {3, 0, 1, 4, 6},
                                      {2, 6, 0, 3, 5},
                                      {3, 7, 1, 0, 2},
                                      {1, 5, 5, 4, 0}};
    for (int i = 0; i < 5; i++) {
        check(same_row(all.dist[i], final_rows[i]), "final row");
    }
    // The previous-vertex matrix, row by row; -1 is "none".
    const std::vector<std::vector<int>> prev{{-1, 0, 1, 0, 3},
                                             {2, -1, 1, 2, 1},
                                             {2, 0, -1, 2, 3},
                                             {2, 0, 3, -1, 3},
                                             {4, 0, 3, 4, -1}};
    check(all.prev == prev, "the previous-vertex matrix");
    check(ShortestPaths::path_to(all, 3, 1) ==
          std::vector<int>{3, 2, 0, 1}, "D -> C -> A -> B");
    check(!ShortestPaths::has_negative_cycle(all),
          "no negative cycle in floyd.txt");
    // Every path read from prev has the length in dist.
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            check(same(path_length(g, ShortestPaths::path_to(
                           all, i, j)), all.dist[i][j]),
                  "a path from prev has the length in dist");
        }
    }

    EdgeWeightedGraph one(2);
    one.add_edge(0, 1, -1);
    EdgeWeightedDigraph both(one);
    ShortestPaths::AllPairs neg = ShortestPaths::floyd_warshall(both);
    check(ShortestPaths::has_negative_cycle(neg) &&
          neg.dist[0][0] == -2 && neg.dist[1][1] == -4,
          "an undirected negative edge is a negative cycle");
    bool cyc = false;
    ShortestPaths::bellman_ford(both, 0, cyc);
    check(cyc, "Bellman-Ford sees it too");
}

// ------------------------------------------- random graphs --
static EdgeWeightedDigraph random_digraph(int V, int E, int lo,
                                          int hi, bool shift) {
    std::vector<int> height(V);
    for (int& h : height) {
        h = rng() % 7;
    }
    EdgeWeightedDigraph g(V);
    for (int i = 0; i < E; i++) {
        int u = rng() % V, v = rng() % V;
        int w = lo + static_cast<int>(rng() % (hi - lo + 1));
        if (shift) {
            w += height[u] - height[v];
        }
        g.add_edge(u, v, w);
    }
    return g;
}

static void test_random() {
    int wrong = 0, negative_tried = 0, cycles = 0;
    for (int trial = 0; trial < 3000; trial++) {
        int V = 1 + rng() % 6;
        int E = rng() % (3 * V + 1);
        int kind = trial % 3;
        EdgeWeightedDigraph g =
            kind == 0 ? random_digraph(V, E, 0, 9, false)
          : kind == 1 ? random_digraph(V, E, 0, 9, true)
                      : random_digraph(V, E, -4, 9, false);
        ShortestPaths::AllPairs all =
            ShortestPaths::floyd_warshall(g);
        bool has_cycle = brute_negative_cycle(g);
        check(ShortestPaths::has_negative_cycle(all) == has_cycle,
              "Floyd-Warshall finds negative cycles");
        if (kind < 2) {
            check(!has_cycle, "shifted weights make no neg. cycle");
        }
        cycles += has_cycle;
        for (int s = 0; s < V; s++) {
            bool neg = false;
            ShortestPaths::Paths b =
                ShortestPaths::bellman_ford(g, s, neg);
            // Bellman-Ford reports a cycle only if s reaches one.
            bool reaches = false;
            for (int v = 0; v < V; v++) {
                reaches = reaches || (all.dist[s][v] < INF &&
                                      all.dist[v][v] < 0);
            }
            check(neg == reaches, "Bellman-Ford finds the cycle");
            if (has_cycle) {
                continue;
            }
            Row truth = brute(g, s);
            check(same_row(all.dist[s], truth),
                  "Floyd-Warshall against every simple path");
            check(same_row(b.dist, truth),
                  "Bellman-Ford against every simple path");
            for (int v = 0; v < V; v++) {
                check(same(path_length(g, ShortestPaths::path_to(
                               b, s, v)), truth[v]),
                      "Bellman-Ford's path has that length");
            }
            std::ostringstream os;
            ShortestPaths::Paths d =
                ShortestPaths::dijkstra(g, s, &os);
            if (kind == 0) {
                check(same_row(d.dist, truth),
                      "Dijkstra against every simple path");
                check(os.str().find("is visited") ==
                      std::string::npos,
                      "no visited vertex is ever improved");
                for (int v = 0; v < V; v++) {
                    check(same(path_length(g, ShortestPaths::path_to(
                                   d, s, v)), truth[v]),
                          "Dijkstra's path has that length");
                }
            } else {
                negative_tried++;
                wrong += !same_row(d.dist, truth);
            }
        }
    }
    // With negative weights, Dijkstra is sometimes wrong.
    check(wrong > 20, "Dijkstra fails on some negative weights");
    check(negative_tried > 1000 && cycles > 100,
          "negative weights and negative cycles were tried");
}

int main() {
    test_digraph();
    test_dijkstra_demo();
    test_negative_demo();
    test_floyd_demo();
    test_random();
    std::cout << checks - failures << " of " << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
