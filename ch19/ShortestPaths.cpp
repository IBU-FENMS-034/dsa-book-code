#include "ShortestPaths.h"

#include <iomanip>
#include <sstream>
#include <utility>
#include "../ch12/BinaryHeap.h"

namespace ShortestPaths {

// The name of vertex v in a trace: its letter, or its number
// when no names were given.
static std::string name(int v, const std::string& names) {
    if (v >= 0 && v < static_cast<int>(names.size())) {
        return std::string(1, names[v]);
    }
    return std::to_string(v);
}

static std::string number(double d) {
    if (d == INF) {
        return "inf";
    }
    std::ostringstream os;
    os << d;
    return os.str();
}

// A weight inside a sum: a negative one in parentheses.
static std::string term(double w) {
    return w < 0 ? "(" + number(w) + ")" : number(w);
}

// One line of Dijkstra's trace, for the edge e = u -> w, as
// the hand trace of the chapter writes it. An edge into a
// visited vertex is shown only if it would have been shorter.
static void report(std::ostream& os, const Paths& paths,
                   const std::vector<bool>& visited,
                   const Edge& e, const std::string& names) {
    const int u = e.get_u();
    const int w = e.get_v();
    const double d = paths.dist[u] + e.get_weight();
    const bool shorter = d < paths.dist[w];
    if (visited[w] && !shorter) {
        return;
    }
    os << "  " << name(w, names) << ": "
       << number(paths.dist[u]) << " + "
       << term(e.get_weight()) << " = " << number(d)
       << (shorter ? " < " : " is not < ")
       << number(paths.dist[w]);
    if (shorter && visited[w]) {
        os << ", but " << name(w, names) << " is visited";
    } else if (shorter) {
        os << ", update";
    }
    os << "\n";
}

Paths dijkstra(const EdgeWeightedDigraph& graph, int s,
               std::ostream* trace,
               const std::string& names) {
    const int V = graph.get_V();
    Paths paths{std::vector<double>(V, INF),
                std::vector<int>(V, -1)};
    std::vector<bool> visited(V, false);
    // Entries are (distance, vertex) pairs, which compare by
    // distance first, so the nearest vertex comes out first.
    BinaryHeap<std::pair<double, int>> min_heap(false);
    paths.dist[s] = 0;
    min_heap.insert({0.0, s});

    while (!min_heap.is_empty()) {
        const int u = min_heap.poll().second;
        if (visited[u]) {
            continue;       // an old entry for u
        }
        // u is the nearest unvisited vertex, and its
        // distance is final from now on.
        visited[u] = true;
        if (trace) {
            *trace << "visit " << name(u, names)
                   << ", distance " << number(paths.dist[u])
                   << "\n";
        }
        for (const Edge& e : graph.get_adj(u)) {
            const int w = e.get_v();
            const double d = paths.dist[u] + e.get_weight();
            if (trace) {
                report(*trace, paths, visited, e, names);
            }
            // The distance of a visited vertex is final, so
            // it is never changed again.
            if (!visited[w] && d < paths.dist[w]) {
                paths.dist[w] = d;
                paths.prev[w] = u;
                min_heap.insert({d, w});
            }
        }
    }
    return paths;
}

Paths bellman_ford(const EdgeWeightedDigraph& graph, int s,
                   bool& negative_cycle) {
    const int V = graph.get_V();
    Paths paths{std::vector<double>(V, INF),
                std::vector<int>(V, -1)};
    paths.dist[s] = 0;
    const std::vector<Edge> edges = graph.get_all_edges();

    // Without a negative cycle, a shortest path has at most
    // V - 1 edges, so V - 1 rounds are enough.
    for (int round = 1; round < V; round++) {
        bool changed = false;
        for (const Edge& e : edges) {
            const int u = e.get_u();
            const int w = e.get_v();
            const double d = paths.dist[u] + e.get_weight();
            if (d < paths.dist[w]) {
                paths.dist[w] = d;
                paths.prev[w] = u;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
    // One more round: if anything can still be shortened, a
    // negative cycle can be reached from s.
    negative_cycle = false;
    for (const Edge& e : edges) {
        const int u = e.get_u();
        const double d = paths.dist[u] + e.get_weight();
        if (d < paths.dist[e.get_v()]) {
            negative_cycle = true;
        }
    }
    return paths;
}

static void print_matrix(const AllPairs& all,
                         std::ostream& os,
                         const std::string& names) {
    const int V = static_cast<int>(all.dist.size());
    os << "   ";
    for (int j = 0; j < V; j++) {
        os << std::setw(4) << name(j, names);
    }
    os << "\n";
    for (int i = 0; i < V; i++) {
        os << std::setw(3) << std::left << name(i, names)
           << std::right;
        for (int j = 0; j < V; j++) {
            os << std::setw(4) << number(all.dist[i][j]);
        }
        os << "\n";
    }
}

AllPairs floyd_warshall(const EdgeWeightedDigraph& graph,
                        std::ostream* trace,
                        const std::string& names) {
    const int V = graph.get_V();
    AllPairs all;
    all.dist.assign(V, std::vector<double>(V, INF));
    all.prev.assign(V, std::vector<int>(V, -1));
    // The paths with no intermediate vertex: from a vertex
    // to itself, and along one edge (the lightest of any
    // parallel edges).
    for (int v = 0; v < V; v++) {
        all.dist[v][v] = 0;
    }
    for (const Edge& e : graph.get_all_edges()) {
        const int u = e.get_u();
        const int v = e.get_v();
        if (e.get_weight() < all.dist[u][v]) {
            all.dist[u][v] = e.get_weight();
            all.prev[u][v] = u;
        }
    }

    // After round k, dist[i][j] is the length of a shortest
    // path from i to j whose intermediate vertices are all
    // among 0 to k.
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                const double d =
                    all.dist[i][k] + all.dist[k][j];
                if (d < all.dist[i][j]) {
                    all.dist[i][j] = d;
                    all.prev[i][j] = all.prev[k][j];
                }
            }
        }
        if (trace) {
            *trace << "through " << name(k, names) << ":\n";
            print_matrix(all, *trace, names);
        }
    }
    return all;
}

bool has_negative_cycle(const AllPairs& all) {
    const int V = static_cast<int>(all.dist.size());
    for (int v = 0; v < V; v++) {
        if (all.dist[v][v] < 0) {
            return true;
        }
    }
    return false;
}

// Follows prev back from v until it reaches s.
static std::vector<int> walk_back(
    const std::vector<int>& prev, int s, int v) {
    if (v != s && prev[v] == -1) {
        return {};
    }
    std::vector<int> path;
    for (int x = v; x != s; x = prev[x]) {
        path.push_back(x);
    }
    path.push_back(s);
    return std::vector<int>(path.rbegin(), path.rend());
}

std::vector<int> path_to(const Paths& paths, int s, int v) {
    return walk_back(paths.prev, s, v);
}

std::vector<int> path_to(const AllPairs& all, int u, int v) {
    return walk_back(all.prev[u], u, v);
}

}
