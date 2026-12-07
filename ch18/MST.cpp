#include "MST.h"

#include "UnionFind.h"

// Adds v to the tree, and puts every edge from v to a vertex
// outside the tree into the priority queue.
void MST::visit(const EdgeWeightedGraph& graph,
                BinaryHeap<Edge>& min_heap,
                std::vector<bool>& visited, int v) {
    visited[v] = true;
    for (const Edge& edge : graph.get_adj(v)) {
        if (!visited[edge.other(v)]) {
            min_heap.insert(edge);
        }
    }
}

void MST::prim(const EdgeWeightedGraph& graph,
               std::ostream* trace) {
    mst.clear();
    if (graph.get_V() == 0) {
        return;
    }
    BinaryHeap<Edge> min_heap(false);
    std::vector<bool> visited(graph.get_V(), false);
    visit(graph, min_heap, visited, 0);

    while (!min_heap.is_empty()) {
        const Edge e = min_heap.poll();
        const int u = e.get_u();
        const int v = e.get_v();
        // Both ends are in the tree already: the edge would
        // close a cycle, so it is no longer eligible.
        if (visited[u] && visited[v]) {
            if (trace) {
                *trace << "skip " << e << "\n";
            }
            continue;
        }
        if (trace) {
            *trace << "take " << e << "\n";
        }
        mst.push_back(e);
        // Exactly one end is new; it joins the tree.
        if (!visited[u]) {
            visit(graph, min_heap, visited, u);
        }
        if (!visited[v]) {
            visit(graph, min_heap, visited, v);
        }
    }
}

void MST::kruskal(const EdgeWeightedGraph& graph,
                  std::ostream* trace) {
    mst.clear();
    BinaryHeap<Edge> min_heap(false);
    for (const Edge& edge : graph.get_all_edges()) {
        min_heap.insert(edge);
    }

    UnionFind uf(graph.get_V());
    const int needed = graph.get_V() - 1;
    while (!min_heap.is_empty() &&
           static_cast<int>(mst.size()) < needed) {
        const Edge e = min_heap.poll();
        const int u = e.get_u();
        const int v = e.get_v();
        // Already connected by tree edges: e would close a
        // cycle.
        if (uf.connected(u, v)) {
            if (trace) {
                *trace << "skip " << e << "\n";
            }
            continue;
        }
        if (trace) {
            *trace << "take " << e << "\n";
        }
        uf.unite(u, v);
        mst.push_back(e);
    }
}

std::vector<Edge> MST::get_edges() const {
    return mst;
}

double MST::get_weight() const {
    double sum = 0;
    for (const Edge& edge : mst) {
        sum += edge.get_weight();
    }
    return sum;
}
