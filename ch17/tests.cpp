// Chapter 17 verification suite. Euler::check_if_eulerian is
// compared with an exhaustive search for Euler trails on
// thousands of small random multigraphs, every trail Fleury's
// algorithm returns is checked edge by edge, and
// Hamilton::find_cycle is compared with a search over all
// orders of the vertices. Every traced example of the chapter
// is checked against its exact output. The graphs are the
// Graph class of Chapter 16.
//
// Compile it with Chapter 16's Graph, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp
//       ../ch16/Graph.cpp Euler.cpp Hamilton.cpp && ./tests
#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "../ch16/Graph.h"
#include "Euler.h"
#include "Hamilton.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

using Edges = std::vector<std::pair<int, int>>;

static Graph make_graph(int V, const Edges& edges) {
    Graph g(V);
    for (const auto& [u, v] : edges) {
        g.add_edge(u, v);
    }
    return g;
}

static std::vector<int> sorted(std::vector<int> v) {
    std::sort(v.begin(), v.end());
    return v;
}

template<typename F>
static bool throws(F f) {
    try {
        f();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

// ------------------------------------------------------ Euler --
// Whether some walk uses every edge exactly once, by trying
// all of them. Returns 2 for a circuit, 1 for a trail only.
static bool walk_all(const Edges& edges, std::vector<bool>& used,
                     int at, int left, int start, bool closed) {
    if (left == 0) {
        return !closed || at == start;
    }
    for (std::size_t i = 0; i < edges.size(); i++) {
        if (used[i]) {
            continue;
        }
        auto [u, v] = edges[i];
        if (u != at && v != at) {
            continue;
        }
        used[i] = true;
        int next = u == at ? v : u;
        if (walk_all(edges, used, next, left - 1, start, closed)) {
            used[i] = false;
            return true;
        }
        used[i] = false;
    }
    return false;
}

static int brute_euler(int V, const Edges& edges) {
    if (edges.empty()) {
        return 2;
    }
    for (bool closed : {true, false}) {
        for (int s = 0; s < V; s++) {
            std::vector<bool> used(edges.size(), false);
            if (walk_all(edges, used, s, edges.size(), s, closed)) {
                return closed ? 2 : 1;
            }
        }
    }
    return 0;
}

// The trail uses every edge of the graph exactly once.
static bool is_euler_trail(int V, const Edges& edges,
                           const std::vector<int>& trail) {
    if (trail.size() != edges.size() + 1) {
        return false;
    }
    std::map<std::pair<int, int>, int> left;
    for (auto [u, v] : edges) {
        left[{std::min(u, v), std::max(u, v)}]++;
    }
    for (std::size_t i = 0; i + 1 < trail.size(); i++) {
        int a = trail[i];
        int b = trail[i + 1];
        if (a < 0 || a >= V || --left[{std::min(a, b),
                                       std::max(a, b)}] < 0) {
            return false;
        }
    }
    return true;
}

static void test_euler() {
    // The examples of the chapter.
    Graph bridges = make_graph(4, {{0, 1}, {0, 1}, {0, 2}, {0, 2},
                                   {0, 3}, {1, 3}, {2, 3}});
    check(Euler::check_if_eulerian(bridges) == 0, "Koenigsberg");
    Graph bowtie = make_graph(6, {{0, 1}, {1, 2}, {2, 0}, {2, 3},
                                  {3, 4}, {4, 2}});
    check(Euler::check_if_eulerian(bowtie) == 2,
          "bow tie with an isolated vertex");
    Graph house = make_graph(5, {{0, 1}, {1, 2}, {2, 3}, {3, 0},
                                 {0, 4}, {4, 1}});
    check(Euler::check_if_eulerian(house) == 1, "house");
    Graph k4 = make_graph(4, {{0, 1}, {0, 2}, {0, 3}, {1, 2},
                              {1, 3}, {2, 3}});
    check(Euler::check_if_eulerian(k4) == 0, "K4");
    Graph two = make_graph(6, {{0, 1}, {1, 2}, {2, 0}, {3, 4},
                               {4, 5}, {5, 3}});
    check(Euler::check_if_eulerian(two) == 0, "two triangles");
    check(Euler::check_if_eulerian(Graph(1)) == 2, "one vertex");
    check(Euler::check_if_eulerian(Graph(3)) == 2, "no edges");
    Graph file("../ch16/graph.txt");
    check(Euler::check_if_eulerian(file) == 0, "graph.txt");

    // Fleury on the worked example, with its exact trace.
    Graph g("fleury.txt");
    check(Euler::check_if_eulerian(g) == 1, "fleury.txt");
    std::ostringstream trace;
    std::vector<int> trail = Euler::fleury(g, 5, &trace);
    check(trail == std::vector<int>{5, 4, 0, 2, 1, 3, 2, 5, 3, 1,
                                    0}, "Fleury trail F to A");
    check(trace.str() ==
          "at 5: take 5-4\nat 4: only 4-0\nat 0: take 0-2\n"
          "at 2: take 2-1\nat 1: bridge 1-0; take 1-3\n"
          "at 3: bridge 3-1; take 3-2\nat 2: only 2-5\n"
          "at 5: only 5-3\nat 3: only 3-1\nat 1: only 1-0\n",
          "Fleury trace");
    check(throws([&] { Euler::fleury(g, 1); }),
          "Fleury must start at an odd vertex");
    check(throws([&] { Euler::fleury(k4, 0); }),
          "Fleury on a graph without a trail");
    std::vector<int> h = Euler::fleury(house, 0);
    check(h.front() == 0 && h.back() == 1, "house from 0 to 1");

    // Random small multigraphs against the exhaustive search,
    // and every Fleury trail checked.
    std::mt19937 rng(1736);
    int kinds[3] = {0, 0, 0};
    for (int trial = 0; trial < 4000; trial++) {
        int V = 1 + rng() % 6;
        int E = rng() % 8;
        Edges edges;
        for (int i = 0; i < E; i++) {
            edges.push_back({static_cast<int>(rng() % V),
                             static_cast<int>(rng() % V)});
        }
        Graph r = make_graph(V, edges);
        int kind = Euler::check_if_eulerian(r);
        kinds[kind]++;
        check(kind == brute_euler(V, edges),
              "check_if_eulerian against exhaustive search");
        if (kind > 0 && E > 0) {
            for (int s = 0; s < V; s++) {
                int d = r.get_adj(s).size();
                if (d == 0 || (kind == 1 && d % 2 == 0)) {
                    continue;
                }
                std::vector<int> t = Euler::fleury(r, s);
                check(is_euler_trail(V, edges, t),
                      "Fleury returns an Euler trail");
                check(kind == 1 || t.front() == t.back(),
                      "Fleury closes a circuit");
            }
        }
    }
    check(kinds[0] > 500 && kinds[1] > 500 && kinds[2] > 500,
          "all three kinds of graph were tried");
}

// --------------------------------------------------- Hamilton --
static bool is_ham_cycle(const Graph& g, const std::vector<int>& c) {
    int V = g.get_V();
    if (static_cast<int>(c.size()) != V + 1 || c.front() != 0
        || c.back() != 0) {
        return false;
    }
    std::vector<int> inner(c.begin(), c.end() - 1);
    std::vector<int> all(V);
    std::iota(all.begin(), all.end(), 0);
    if (sorted(inner) != all) {
        return false;
    }
    for (int i = 0; i < V; i++) {
        const auto& adj = g.get_adj(c[i]);
        if (std::find(adj.begin(), adj.end(), c[i + 1])
            == adj.end()) {
            return false;
        }
    }
    return true;
}

static bool brute_ham(const Graph& g) {
    int V = g.get_V();
    std::vector<int> order(V);
    std::iota(order.begin(), order.end(), 0);
    do {
        std::vector<int> c = order;
        c.push_back(0);
        if (is_ham_cycle(g, c)) {
            return true;
        }
    } while (std::next_permutation(order.begin() + 1, order.end()));
    return false;
}

static void test_hamilton() {
    Graph g("hamilton.txt");
    std::ostringstream trace;
    std::vector<int> c = Hamilton::find_cycle(g, &trace);
    check(c == std::vector<int>{0, 3, 4, 5, 2, 1, 0},
          "the chapter's cycle");
    check(trace.str() == "0 3 4 1 2 5: no edge back to 0\n"
                         "0 3 4 1 2: dead end\n"
                         "0 3 4 1: dead end\n",
          "the chapter's trace");

    Graph square = make_graph(5, {{0, 1}, {1, 2}, {2, 3}, {3, 0},
                                  {2, 4}});
    check(Hamilton::find_cycle(square).empty(),
          "a vertex of degree 1 rules a cycle out");
    Graph claw = make_graph(4, {{0, 1}, {0, 2}, {0, 3}});
    check(Hamilton::find_cycle(claw).empty(), "claw");
    Graph petersen(10);
    for (int i = 0; i < 5; i++) {
        petersen.add_edge(i, (i + 1) % 5);
        petersen.add_edge(5 + i, 5 + (i + 2) % 5);
        petersen.add_edge(i, 5 + i);
    }
    std::ostringstream ptrace;
    check(Hamilton::find_cycle(petersen, &ptrace).empty(),
          "the Petersen graph has no Hamiltonian cycle");
    std::string pt = ptrace.str();
    check(std::count(pt.begin(), pt.end(), '\n') == 274,
          "Petersen: 274 abandoned paths");
    check(Hamilton::find_cycle(Graph(2)).empty(), "two vertices");

    std::mt19937 rng(1857);
    int found = 0;
    for (int trial = 0; trial < 3000; trial++) {
        int V = 3 + rng() % 5;
        int E = V + rng() % (V * (V - 1) / 2 + 1);
        Graph r(V);
        for (int i = 0; i < E; i++) {
            int u = rng() % V;
            int v = rng() % V;
            if (u != v) {
                r.add_edge(u, v);
            }
        }
        std::vector<int> cycle = Hamilton::find_cycle(r);
        bool has = brute_ham(r);
        check(has == !cycle.empty(),
              "find_cycle against all orders of the vertices");
        if (!cycle.empty()) {
            found++;
            check(is_ham_cycle(r, cycle), "a valid cycle");
        }
    }
    check(found > 300 && found < 2700, "both outcomes were tried");
}

int main() {
    test_euler();
    test_hamilton();
    std::cout << checks - failures << " of " << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
