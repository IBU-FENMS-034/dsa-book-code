// An undirected graph with vertices 0 to V - 1, stored as
// an array of adjacency lists: adj[v] holds the neighbours
// of v.
#ifndef CH16_GRAPH_H
#define CH16_GRAPH_H

#include <vector>

class Graph {
private:
    int V{};
    int E{};
    std::vector<int>* adj{};

    void validate_vertex(int v) const;

public:
    explicit Graph(int V);
    explicit Graph(const char* file_path);
    Graph(const Graph& src);
    Graph& operator=(const Graph& src);
    Graph(Graph&& src) noexcept;
    Graph& operator=(Graph&& src) noexcept;
    ~Graph();

    void add_edge(int u, int v);
    int get_V() const;
    int get_E() const;
    const std::vector<int>& get_adj(int v) const;
};

#endif
