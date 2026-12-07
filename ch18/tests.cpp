// Chapter 18 verification suite. Depth-first and
// breadth-first search, union-find, and Prim's and Kruskal's
// algorithms are checked on the files in this folder, with
// every output that the chapter quotes checked against its
// exact text, and on thousands of small random graphs
// against slow methods that are obviously correct:
// reachability by repeated marking, distances by repeated
// relaxation, and minimum spanning trees by trying every set
// of V - 1 edges.
//
// Compile it with the classes of Chapter 16, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp
//       ../ch16/Graph.cpp ../ch16/Edge.cpp
//       ../ch16/EdgeWeightedGraph.cpp GraphSearch.cpp
//       UnionFind.cpp MST.cpp && ./tests
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "../ch16/EdgeWeightedGraph.h"
#include "../ch16/Graph.h"
#include "GraphSearch.h"
#include "MST.h"
#include "UnionFind.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

static std::mt19937 rng(18);

using List = std::vector<int>;

// ------------------------------------------- slow references --
// Which vertices can be reached from s: mark s, then keep
// marking the neighbours of marked vertices until nothing
// changes.
static std::vector<bool> reachable(const Graph& g, int s) {
    std::vector<bool> marked(g.get_V(), false);
    marked[s] = true;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int v = 0; v < g.get_V(); v++) {
            if (!marked[v]) {
                continue;
            }
            for (const int w : g.get_adj(v)) {
                if (!marked[w]) {
                    marked[w] = true;
                    changed = true;
                }
            }
        }
    }
    return marked;
}

// The fewest edges from s to every vertex, -1 if unreachable,
// by relaxing every edge until nothing changes.
static List fewest_edges(const Graph& g, int s) {
    List d(g.get_V(), -1);
    d[s] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int v = 0; v < g.get_V(); v++) {
            if (d[v] < 0) {
                continue;
            }
            for (const int w : g.get_adj(v)) {
                if (d[w] < 0 || d[v] + 1 < d[w]) {
                    d[w] = d[v] + 1;
                    changed = true;
                }
            }
        }
    }
    return d;
}

static Graph random_graph(int V, int E) {
    Graph g(V);
    for (int i = 0; i < E; i++) {
        g.add_edge(rng() % V, rng() % V);
    }
    return g;
}

// ------------------------------------------------ the demos --
static void test_search_demo() {
    Graph g("search.txt");
    check(g.get_V() == 7 && g.get_E() == 7, "search.txt V and E");
    check(GraphSearch::dfs(g, 1) == List{1, 2, 3, 4, 6, 5},
          "dfs from 1 is 1 2 3 4 6 5");
    check(GraphSearch::dfs_stack(g, 1) == List{1, 2, 3, 4, 6, 5},
          "dfs_stack from 1 is 1 2 3 4 6 5");
    check(GraphSearch::bfs(g, 1) == List{1, 2, 5, 3, 4, 6},
          "bfs from 1 is 1 2 5 3 4 6");
    List parents = GraphSearch::bfs_parents(g, 1);
    check(parents == List{-1, -1, 1, 2, 5, 1, 4}, "bfs parents");
    check(GraphSearch::path_to(parents, 1, 6) == List{1, 5, 4, 6},
          "path from 1 to 6");
    check(GraphSearch::path_to(parents, 1, 1) == List{1},
          "path from 1 to itself");
    check(GraphSearch::path_to(parents, 1, 0).empty(),
          "no path from 1 to 0");
    check(GraphSearch::components(g) == List{0, 1, 1, 1, 1, 1, 1},
          "components of search.txt");
    check(GraphSearch::dfs(g, 0) == List{0}, "dfs from 0");
    check(GraphSearch::bfs(g, 0) == List{0}, "bfs from 0");

    // The same graph with the edge 4-5 before 4-6.
    Graph h(7);
    for (const auto& e : std::vector<std::pair<int, int>>{
             {1, 2}, {1, 5}, {2, 3}, {2, 5}, {3, 4}, {4, 5},
             {4, 6}}) {
        h.add_edge(e.first, e.second);
    }
    check(GraphSearch::dfs(h, 1) == List{1, 2, 3, 4, 5, 6},
          "dfs with 4-5 first is 1 2 3 4 5 6");
    check(GraphSearch::bfs(h, 1) == List{1, 2, 5, 3, 4, 6},
          "bfs does not change");

    // The exact output of the search part of the demo.
    std::ostringstream os;
    for (const int v : GraphSearch::dfs(g, 3)) {
        os << v << " ";
    }
    check(os.str() == "3 2 1 5 4 6 ", "dfs from 3");
}

static void test_search_random() {
    int tried = 0;
    for (int trial = 0; trial < 3000; trial++) {
        int V = 1 + rng() % 9;
        int E = rng() % (2 * V + 1);
        Graph g = random_graph(V, E);
        int s = rng() % V;
        List d = GraphSearch::dfs(g, s);
        List ds = GraphSearch::dfs_stack(g, s);
        List b = GraphSearch::bfs(g, s);
        std::vector<bool> r = reachable(g, s);
        int count = static_cast<int>(std::count(r.begin(), r.end(),
                                                true));
        check(d == ds, "dfs_stack visits in the order of dfs");
        check(static_cast<int>(d.size()) == count &&
              static_cast<int>(b.size()) == count,
              "both searches visit every reachable vertex once");
        check(!d.empty() && d[0] == s && b[0] == s,
              "both searches start at s");
        std::set<int> sd(d.begin(), d.end()), sb(b.begin(), b.end());
        check(static_cast<int>(sd.size()) == count &&
              static_cast<int>(sb.size()) == count,
              "no vertex visited twice");
        for (const int v : d) {
            check(r[v], "dfs visits only reachable vertices");
        }
        // BFS visits the vertices in order of distance, and
        // its parents give paths with the fewest edges.
        List fe = fewest_edges(g, s);
        for (std::size_t i = 1; i < b.size(); i++) {
            check(fe[b[i - 1]] <= fe[b[i]],
                  "bfs visits in order of distance");
        }
        List parents = GraphSearch::bfs_parents(g, s);
        for (int v = 0; v < V; v++) {
            List p = GraphSearch::path_to(parents, s, v);
            if (fe[v] < 0) {
                check(p.empty(), "no path to an unreachable vertex");
                continue;
            }
            check(static_cast<int>(p.size()) == fe[v] + 1,
                  "bfs path has the fewest edges");
            check(p.front() == s && p.back() == v, "path ends");
            for (std::size_t i = 1; i < p.size(); i++) {
                const List& adj = g.get_adj(p[i - 1]);
                check(std::find(adj.begin(), adj.end(), p[i]) !=
                      adj.end(), "path follows edges");
            }
        }
        // Components: same number exactly when reachable.
        List id = GraphSearch::components(g);
        for (int v = 0; v < V; v++) {
            check((id[v] == id[s]) == r[v],
                  "components agree with reachability");
        }
        tried++;
    }
    check(tried == 3000, "all random graphs tried");
}

// ----------------------------------------------- union-find --
static void test_union_find() {
    UnionFind uf(10);
    uf.unite(2, 1);
    uf.unite(4, 3);
    uf.unite(8, 4);
    uf.unite(9, 3);
    uf.unite(6, 5);
    List sets;
    for (int i = 0; i < 10; i++) {
        sets.push_back(uf.find(i));
    }
    check(sets == List{0, 1, 1, 3, 3, 5, 5, 7, 3, 3},
          "the sets array of the example");
    check(uf.connected(3, 8) && !uf.connected(2, 9),
          "3-8 connected, 2-9 not");
    uf.unite(5, 2);
    sets.clear();
    for (int i = 0; i < 10; i++) {
        sets.push_back(uf.find(i));
    }
    check(sets == List{0, 1, 1, 3, 3, 1, 1, 7, 3, 3},
          "after unite(5, 2)");
    bool threw = false;
    try {
        UnionFind bad(-1);
    } catch (const std::exception&) {
        threw = true;
    }
    check(threw, "negative size throws");

    // Random unions against reachability in the graph of the
    // same unions.
    for (int trial = 0; trial < 1000; trial++) {
        int n = 1 + rng() % 10;
        UnionFind r(n);
        Graph g(n);
        int ops = rng() % (2 * n);
        for (int i = 0; i < ops; i++) {
            int u = rng() % n, v = rng() % n;
            r.unite(u, v);
            g.add_edge(u, v);
        }
        for (int u = 0; u < n; u++) {
            std::vector<bool> reach = reachable(g, u);
            for (int v = 0; v < n; v++) {
                check(r.connected(u, v) == reach[v],
                      "union-find agrees with the graph");
            }
        }
    }
}

// ------------------------------------------------------ MST --
static std::string trace_of(const EdgeWeightedGraph& g,
                            bool prim) {
    std::ostringstream os;
    MST mst;
    if (prim) {
        mst.prim(g, &os);
    } else {
        mst.kruskal(g, &os);
    }
    return os.str();
}

// The lightest spanning tree by trying every set of V - 1
// edges; INFINITY if the graph has no spanning tree.
static double brute_mst(const EdgeWeightedGraph& g) {
    std::vector<Edge> edges = g.get_all_edges();
    const int V = g.get_V();
    const int E = static_cast<int>(edges.size());
    if (V <= 1) {
        return 0;
    }
    double best = INFINITY;
    std::vector<bool> pick(E, false);
    std::fill(pick.begin(), pick.begin() + std::min(E, V - 1),
              true);
    if (E < V - 1) {
        return best;
    }
    do {
        Graph t(V);
        double w = 0;
        for (int i = 0; i < E; i++) {
            if (pick[i]) {
                t.add_edge(edges[i].get_u(), edges[i].get_v());
                w += edges[i].get_weight();
            }
        }
        std::vector<bool> r = reachable(t, 0);
        if (std::count(r.begin(), r.end(), true) == V) {
            best = std::min(best, w);
        }
    } while (std::prev_permutation(pick.begin(), pick.end()));
    return best;
}

static void test_mst_demo() {
    EdgeWeightedGraph g("mst.txt");
    check(g.get_V() == 8 && g.get_E() == 16, "mst.txt V and E");
    check(trace_of(g, true) ==
          "take [(0,7): 0.16]\ntake [(7,1): 0.19]\n"
          "take [(0,2): 0.26]\ntake [(2,3): 0.17]\n"
          "take [(7,5): 0.28]\nskip [(1,3): 0.29]\n"
          "skip [(1,5): 0.32]\nskip [(7,2): 0.34]\n"
          "take [(5,4): 0.35]\nskip [(1,2): 0.36]\n"
          "skip [(7,4): 0.37]\nskip [(0,4): 0.38]\n"
          "take [(2,6): 0.4]\nskip [(3,6): 0.52]\n"
          "skip [(0,6): 0.58]\nskip [(4,6): 0.93]\n",
          "Prim's trace on mst.txt");
    check(trace_of(g, false) ==
          "take [(0,7): 0.16]\ntake [(2,3): 0.17]\n"
          "take [(1,7): 0.19]\ntake [(0,2): 0.26]\n"
          "take [(5,7): 0.28]\nskip [(1,3): 0.29]\n"
          "skip [(1,5): 0.32]\nskip [(2,7): 0.34]\n"
          "take [(4,5): 0.35]\nskip [(1,2): 0.36]\n"
          "skip [(4,7): 0.37]\nskip [(0,4): 0.38]\n"
          "take [(2,6): 0.4]\n",
          "Kruskal's trace on mst.txt");
    MST mst;
    mst.prim(g);
    check(std::fabs(mst.get_weight() - 1.81) < 1e-9,
          "Prim's weight 1.81");
    check(mst.get_edges().size() == 7, "seven edges");
    mst.kruskal(g);
    check(std::fabs(mst.get_weight() - 1.81) < 1e-9,
          "Kruskal's weight 1.81");
    check(std::fabs(brute_mst(g) - 1.81) < 1e-9,
          "1.81 is the minimum over all spanning trees");

    // A second run replaces the first.
    mst.prim(g);
    check(mst.get_edges().size() == 7, "a rerun starts afresh");
    EdgeWeightedGraph empty(0);
    mst.prim(empty);
    check(mst.get_edges().empty(), "prim on an empty graph");
    mst.kruskal(empty);
    check(mst.get_edges().empty(), "kruskal on an empty graph");
}

static void test_mst_random() {
    int connected = 0;
    for (int trial = 0; trial < 2000; trial++) {
        int V = 1 + rng() % 6;
        int E = rng() % 11;
        EdgeWeightedGraph g(V);
        for (int i = 0; i < E; i++) {
            // Small integer weights, so that ties happen.
            g.add_edge(rng() % V, rng() % V, 1 + rng() % 5);
        }
        MST p, k;
        p.prim(g);
        k.kruskal(g);
        // The components, from a Graph with the same edges.
        Graph plain(V);
        for (const Edge& e : g.get_all_edges()) {
            plain.add_edge(e.get_u(), e.get_v());
        }
        List id = GraphSearch::components(plain);
        int comps = *std::max_element(id.begin(), id.end()) + 1;
        check(static_cast<int>(k.get_edges().size()) == V - comps,
              "Kruskal: a spanning forest of V - C edges");
        // Neither result contains a cycle.
        for (const MST* m : {&p, &k}) {
            UnionFind uf(V);
            bool cycle = false;
            for (const Edge& e : m->get_edges()) {
                cycle = cycle || uf.connected(e.get_u(), e.get_v());
                uf.unite(e.get_u(), e.get_v());
            }
            check(!cycle, "no cycle among the tree edges");
        }
        if (comps == 1) {
            connected++;
            double best = brute_mst(g);
            check(std::fabs(p.get_weight() - best) < 1e-9,
                  "Prim finds a minimum spanning tree");
            check(std::fabs(k.get_weight() - best) < 1e-9,
                  "Kruskal finds a minimum spanning tree");
            check(static_cast<int>(p.get_edges().size()) == V - 1,
                  "Prim: V - 1 edges");
        } else {
            std::vector<bool> r = reachable(plain, 0);
            int count = static_cast<int>(
                std::count(r.begin(), r.end(), true));
            check(static_cast<int>(p.get_edges().size()) ==
                  count - 1, "Prim: the tree of 0's component");
        }
    }
    check(connected > 300 && connected < 1900,
          "connected and disconnected graphs were tried");
}

int main() {
    test_search_demo();
    test_search_random();
    test_union_find();
    test_mst_demo();
    test_mst_random();
    std::cout << checks - failures << " of " << checks
              << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
