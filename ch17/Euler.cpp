#include "Euler.h"

#include <algorithm>
#include <stdexcept>

namespace Euler {
// The adjacency lists of a graph, as a value we can change.
using Lists = std::vector<std::vector<int>>;

static Lists copy_lists(const Graph& graph) {
    Lists adj(graph.get_V());
    for (int v = 0; v < graph.get_V(); v++) {
        adj[v] = graph.get_adj(v);
    }
    return adj;
}

// How many vertices can be reached from s. Each round marks
// the unmarked neighbours of every marked vertex, until a
// round marks nothing new. This is simple and slow; the
// searches of Chapter 18 do the same job in one pass.
static int count_reachable(const Lists& adj, int s) {
    std::vector<bool> marked(adj.size(), false);
    marked[s] = true;
    int count = 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (std::size_t v = 0; v < adj.size(); v++) {
            if (!marked[v]) {
                continue;
            }
            for (const int w : adj[v]) {
                if (!marked[w]) {
                    marked[w] = true;
                    count++;
                    changed = true;
                }
            }
        }
    }
    return count;
}

int check_if_eulerian(const Graph& graph) {
    const Lists adj = copy_lists(graph);
    int odd = 0;
    int with_edges = 0;
    int first = -1;
    for (int v = 0; v < graph.get_V(); v++) {
        const int degree = adj[v].size();
        if (degree > 0) {
            with_edges++;
            if (first == -1) {
                first = v;
            }
        }
        if (degree % 2 != 0) {
            odd++;
        }
    }
    // No edges at all: there is nothing to walk along.
    if (with_edges == 0) {
        return 2;
    }
    // Every vertex with an edge must be reachable from the
    // first one; vertices of degree 0 do not matter.
    if (count_reachable(adj, first) != with_edges) {
        return 0;
    }
    if (odd == 0) {
        return 2;
    }
    if (odd == 2) {
        return 1;
    }
    return 0;
}

// Removes one copy of the edge u-v from the lists.
static void remove_edge(Lists& adj, int u, int v) {
    adj[u].erase(std::find(adj[u].begin(), adj[u].end(), v));
    adj[v].erase(std::find(adj[v].begin(), adj[v].end(), u));
}

// Whether u-v is a bridge of the remaining graph, that is,
// whether removing it leaves fewer vertices reachable
// from u than before.
static bool is_bridge(const Lists& adj, int u, int v) {
    Lists rest = adj;
    remove_edge(rest, u, v);
    return count_reachable(rest, u) < count_reachable(adj, u);
}

// The vertex that Fleury's algorithm moves to from u: the
// other end of the first edge that is not a bridge, or of
// the only edge that u has left.
static int next_vertex(const Lists& adj, int u,
                       std::ostream* trace) {
    if (adj[u].size() == 1) {
        if (trace) {
            *trace << " only " << u << "-" << adj[u][0];
        }
        return adj[u][0];
    }
    for (const int v : adj[u]) {
        if (!is_bridge(adj, u, v)) {
            if (trace) {
                *trace << " take " << u << "-" << v;
            }
            return v;
        }
        if (trace) {
            *trace << " bridge " << u << "-" << v << ";";
        }
    }
    // Not reached: when u has two or more edges left, at
    // least one of them is not a bridge.
    throw std::logic_error("every edge is a bridge");
}

std::vector<int> fleury(const Graph& graph, int start,
                        std::ostream* trace) {
    const int kind = check_if_eulerian(graph);
    Lists adj = copy_lists(graph);
    if (kind == 0) {
        throw std::invalid_argument("no Euler trail");
    }
    if (kind == 1 && adj[start].size() % 2 == 0) {
        throw std::invalid_argument("start at an odd vertex");
    }
    if (graph.get_E() > 0 && adj[start].empty()) {
        throw std::invalid_argument("start has no edges");
    }
    std::vector<int> trail{start};
    int u = start;
    while (!adj[u].empty()) {
        if (trace) {
            *trace << "at " << u << ":";
        }
        const int v = next_vertex(adj, u, trace);
        if (trace) {
            *trace << "\n";
        }
        remove_edge(adj, u, v);
        trail.push_back(v);
        u = v;
    }
    return trail;
}
}
