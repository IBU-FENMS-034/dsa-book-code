// An undirected graph whose edges carry weights. adj[v] holds
// the Edge objects of all edges that touch v.
#ifndef CH16_EDGEWEIGHTEDGRAPH_H
#define CH16_EDGEWEIGHTEDGRAPH_H

#include <vector>
#include "Edge.h"

class EdgeWeightedGraph {
private:
    int V{};
    int E{};
    std::vector<Edge>* adj{};

    void validate_vertex(int v) const;

public:
    explicit EdgeWeightedGraph(int V);
    explicit EdgeWeightedGraph(const char* file_path);
    EdgeWeightedGraph(const EdgeWeightedGraph& src);
    EdgeWeightedGraph& operator=(
        const EdgeWeightedGraph& src);
    EdgeWeightedGraph(EdgeWeightedGraph&& src) noexcept;
    EdgeWeightedGraph& operator=(
        EdgeWeightedGraph&& src) noexcept;
    ~EdgeWeightedGraph();

    void add_edge(int u, int v, double w);
    int get_V() const;
    int get_E() const;
    const std::vector<Edge>& get_adj(int v) const;
    std::vector<Edge> get_all_edges() const;
};

#endif
