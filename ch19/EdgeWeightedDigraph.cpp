#include "EdgeWeightedDigraph.h"

#include <fstream>
#include <stdexcept>

// A vector of vectors cleans up after itself, so this class
// needs none of the Rule of Five that EdgeWeightedGraph
// writes out by hand: the defaults copy and move correctly.
EdgeWeightedDigraph::EdgeWeightedDigraph(int V) {
    if (V < 0) {
        throw std::invalid_argument("negative vertex count");
    }
    this->V = V;
    adj.resize(V);
}

// The file format of EdgeWeightedGraph, but every line
// "u v w" is one directed edge u -> v.
EdgeWeightedDigraph::EdgeWeightedDigraph(
    const char* file_path) {
    std::ifstream fs(file_path);
    if (!fs) {
        throw std::runtime_error("cannot open graph file");
    }
    int edges{0};
    fs >> V >> edges;
    adj.resize(V);
    for (int i = 0; i < edges; i++) {
        int u, v;
        double w;
        fs >> u >> v >> w;
        add_edge(u, v, w);
    }
}

EdgeWeightedDigraph::EdgeWeightedDigraph(
    const EdgeWeightedGraph& graph) {
    V = graph.get_V();
    adj.resize(V);
    // Each undirected edge is in the lists of both its ends,
    // so walking all the lists meets it once from each side.
    for (int u = 0; u < V; u++) {
        for (const Edge& e : graph.get_adj(u)) {
            add_edge(u, e.other(u), e.get_weight());
        }
    }
}

void EdgeWeightedDigraph::validate_vertex(int v) const {
    if (v < 0 || v >= V) {
        throw std::out_of_range("no such vertex");
    }
}

void EdgeWeightedDigraph::add_edge(int u, int v, double w) {
    validate_vertex(u);
    validate_vertex(v);
    adj[u].push_back(Edge(u, v, w));
    ++E;
}

int EdgeWeightedDigraph::get_V() const {
    return V;
}

int EdgeWeightedDigraph::get_E() const {
    return E;
}

const std::vector<Edge>& EdgeWeightedDigraph::get_adj(
    int v) const {
    validate_vertex(v);
    return adj[v];
}

// Every edge once, since every directed edge is in exactly
// one list.
std::vector<Edge> EdgeWeightedDigraph::get_all_edges() const {
    std::vector<Edge> edges;
    for (int v = 0; v < V; v++) {
        for (const Edge& e : adj[v]) {
            edges.push_back(e);
        }
    }
    return edges;
}
