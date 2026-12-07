// A directed graph whose edges carry weights. adj[u] holds an
// Edge(u, v, w) for every edge u -> v; the Edge class of
// Chapter 16 serves for both kinds of graph, with get_u() as
// the tail and get_v() as the head.
#ifndef CH19_EDGE_WEIGHTED_DIGRAPH_H
#define CH19_EDGE_WEIGHTED_DIGRAPH_H

#include <vector>
#include "../ch16/Edge.h"
#include "../ch16/EdgeWeightedGraph.h"

class EdgeWeightedDigraph {
private:
    int V{};
    int E{};
    std::vector<std::vector<Edge>> adj;

    void validate_vertex(int v) const;

public:
    explicit EdgeWeightedDigraph(int V);
    explicit EdgeWeightedDigraph(const char* file_path);
    // Every undirected edge u-v becomes the two directed
    // edges u -> v and v -> u, with the same weight.
    explicit EdgeWeightedDigraph(
        const EdgeWeightedGraph& graph);

    void add_edge(int u, int v, double w);
    int get_V() const;
    int get_E() const;
    const std::vector<Edge>& get_adj(int v) const;
    std::vector<Edge> get_all_edges() const;
};

#endif
