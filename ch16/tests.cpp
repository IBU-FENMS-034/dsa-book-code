// Chapter 16 verification suite. The three graph classes and
// Edge are checked on the files in this folder and on random
// graphs: vertex and edge counts, adjacency lists, the
// handshake lemma, self-loops and parallel edges, reversal,
// get_all_edges, the errors they throw, and the Rule of Five.
// Every output of the chapter is checked against its exact
// text.
//
// Compile it with the four class files, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp
//       Graph.cpp Digraph.cpp Edge.cpp EdgeWeightedGraph.cpp
//       && ./tests
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "Digraph.h"
#include "EdgeWeightedGraph.h"
#include "Graph.h"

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

// ------------------------------------------------------ Graph --
static void test_graph() {
    Graph g("graph.txt");
    check(g.get_V() == 10 && g.get_E() == 10, "graph.txt V and E");
    check(g.get_adj(0) == std::vector<int>{1, 2}, "adj(0)");
    check(g.get_adj(3) == std::vector<int>{1, 4, 5}, "adj(3)");
    check(g.get_adj(9).empty(), "vertex 9 is isolated");
    int degrees = 0;
    std::map<int, int> by_degree;
    for (int v = 0; v < g.get_V(); v++) {
        degrees += g.get_adj(v).size();
        by_degree[g.get_adj(v).size()]++;
    }
    check(degrees == 2 * g.get_E(), "handshake on graph.txt");
    check(by_degree[3] == 3 && by_degree[1] == 1
          && by_degree[0] == 1 && by_degree[2] == 5,
          "degrees of graph.txt");

    Graph loop(3);
    loop.add_edge(1, 1);
    loop.add_edge(0, 1);
    loop.add_edge(0, 1);
    check(loop.get_adj(1).size() == 4, "self-loop counts twice");
    check(loop.get_E() == 3, "parallel edges are counted");

    check(throws([&] { loop.add_edge(0, 3); }), "add_edge range");
    check(throws([&] { loop.add_edge(-1, 0); }), "negative vertex");
    check(throws([&] { (void) loop.get_adj(3); }), "get_adj range");
    check(throws([] { Graph bad("no-such-file.txt"); }),
          "missing file");
    check(throws([] { Graph bad(-1); }), "negative V");

    // Random graphs: the handshake lemma, and the number of
    // vertices of odd degree is even.
    std::mt19937 rng(16);
    for (int trial = 0; trial < 2000; trial++) {
        int V = 1 + rng() % 12;
        int E = rng() % 30;
        Graph r(V);
        for (int i = 0; i < E; i++) {
            r.add_edge(rng() % V, rng() % V);
        }
        int sum = 0;
        int odd = 0;
        for (int v = 0; v < V; v++) {
            sum += r.get_adj(v).size();
            odd += r.get_adj(v).size() % 2;
        }
        check(sum == 2 * r.get_E(), "handshake, random graph");
        check(odd % 2 == 0, "odd vertices come in pairs");
    }
}

// ------------------------------------------------ Rule of Five --
static std::vector<int> ends(const std::vector<int>& adj) {
    return adj;
}

static std::vector<int> ends(const std::vector<Edge>& adj) {
    std::vector<int> out;
    for (const Edge& e : adj) {
        out.push_back(e.get_v());
    }
    return out;
}

template<typename G>
static std::vector<std::vector<int>> lists(const G& g) {
    std::vector<std::vector<int>> out;
    for (int v = 0; v < g.get_V(); v++) {
        out.push_back(ends(g.get_adj(v)));
    }
    return out;
}

template<typename G, typename Add>
static void test_rule_of_five(const char* file,
                              const std::string& name, Add add) {
    G original(file);
    const auto before = lists(original);

    G copy(original);
    check(lists(copy) == before, name + " copy constructor");
    add(copy);
    check(lists(original) == before, name + " copy is deep");

    G assigned(2);
    assigned = original;
    check(lists(assigned) == before, name + " copy assignment");
    G& self = assigned;
    assigned = self;
    check(lists(assigned) == before, name + " self-assignment");

    G moved(std::move(copy));
    check(moved.get_E() == original.get_E() + 1,
          name + " move constructor");
    check(copy.get_V() == 0 && copy.get_E() == 0,
          name + " moved-from is empty");

    G target(3);
    target = std::move(moved);
    check(target.get_E() == original.get_E() + 1,
          name + " move assignment");
    check(moved.get_V() == 0, name + " moved-from after =");
    G& again = target;
    target = std::move(again);
    check(target.get_E() == original.get_E() + 1,
          name + " self-move");
}

// ---------------------------------------------------- Digraph --
static void test_digraph() {
    Digraph d("digraph.txt");
    check(d.get_V() == 6 && d.get_E() == 8, "digraph.txt V, E");
    check(d.get_adj(3) == std::vector<int>{4, 5}, "out of 3");
    check(d.get_adj(5).empty(), "5 has no out-edges");
    Digraph r = d.reverse();
    check(r.get_E() == d.get_E(), "reverse keeps E");
    check(r.get_adj(3) == std::vector<int>{1, 4}, "in of 3");
    check(r.get_adj(0) == std::vector<int>{2}, "in of 0");
    Digraph rr = r.reverse();
    for (int v = 0; v < d.get_V(); v++) {
        check(sorted(rr.get_adj(v)) == sorted(d.get_adj(v)),
              "reversing twice gives the digraph back");
    }
    int out = 0;
    int in = 0;
    for (int v = 0; v < d.get_V(); v++) {
        out += d.get_adj(v).size();
        in += r.get_adj(v).size();
    }
    check(out == d.get_E() && in == d.get_E(),
          "out-degrees and in-degrees both sum to E");
    Digraph one(2);
    one.add_edge(0, 1);
    check(one.get_adj(1).empty(), "u -> v is not v -> u");
}

// ------------------------------------------ Edge and weighted --
static void test_weighted() {
    Edge e(3, 7, 2.5);
    check(e.other(3) == 7 && e.other(7) == 3, "Edge::other");
    check(throws([&] { (void) e.other(4); }), "other throws");
    std::ostringstream os;
    os << e;
    check(os.str() == "[(3,7): 2.5]", "operator<<");
    Edge f(0, 1, 4.0);
    check(e < f && f > e && e <= f && f >= e && e != f,
          "edges compare by weight");
    check(Edge(0, 1, 1.0) == Edge(5, 6, 1.0),
          "== looks at the weight only");

    EdgeWeightedGraph g("weighted.txt");
    check(g.get_V() == 6 && g.get_E() == 8, "weighted V and E");
    std::ostringstream at3;
    for (const Edge& x : g.get_adj(3)) {
        at3 << x << " ";
    }
    check(at3.str() == "[(3,1): 10] [(3,4): 3] [(3,5): 6.5] ",
          "edges at 3");
    auto all = g.get_all_edges();
    check(static_cast<int>(all.size()) == g.get_E(),
          "get_all_edges returns E edges");
    double total = 0;
    for (const Edge& x : all) {
        total += x.get_weight();
        check(x.get_u() < x.get_v(), "each edge from its smaller end");
    }
    check(total == 60.5, "total weight of weighted.txt");

    EdgeWeightedGraph loops(3);
    loops.add_edge(1, 1, 5.0);
    loops.add_edge(1, 1, 6.0);
    loops.add_edge(0, 2, 1.0);
    loops.add_edge(0, 2, 2.0);
    auto le = loops.get_all_edges();
    check(le.size() == 4, "self-loops and parallel edges, once");
    double w = 0;
    for (const Edge& x : le) {
        w += x.get_weight();
    }
    check(w == 14.0, "the right copies of the self-loops");
    check(throws([&] { loops.add_edge(0, 3, 1.0); }),
          "weighted add_edge range");
}

int main() {
    test_graph();
    test_rule_of_five<Graph>("graph.txt", "Graph",
                             [](Graph& g) { g.add_edge(0, 1); });
    test_rule_of_five<Digraph>("digraph.txt", "Digraph",
                               [](Digraph& g) { g.add_edge(0, 1); });
    test_rule_of_five<EdgeWeightedGraph>(
        "weighted.txt", "EdgeWeightedGraph",
        [](EdgeWeightedGraph& g) { g.add_edge(0, 1, 1.0); });
    test_digraph();
    test_weighted();
    std::cout << checks - failures << " of " << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
