#include "Graph.h"

#include <fstream>
#include <stdexcept>

// A graph with V vertices and no edges.
Graph::Graph(int V) {
    if (V < 0) {
        throw std::invalid_argument("negative vertex count");
    }
    this->V = V;
    adj = new std::vector<int>[V];
}

// A graph read from a file: the number of vertices, the
// number of edges, and then one pair of vertices per edge.
Graph::Graph(const char* file_path) {
    std::ifstream fs(file_path);
    if (!fs) {
        throw std::runtime_error("cannot open graph file");
    }
    int E{0};
    fs >> this->V;
    fs >> E;
    adj = new std::vector<int>[V];

    for (int i = 0; i < E; i++) {
        int u, v;
        fs >> u >> v;
        add_edge(u, v);
    }
}

Graph::~Graph() {
    delete[] adj;
}

Graph::Graph(const Graph& src) {
    V = src.V;
    E = src.E;
    adj = new std::vector<int>[src.V];

    for (int i = 0; i < src.V; i++) {
        adj[i] = src.adj[i];
    }
}

Graph& Graph::operator=(const Graph& src) {
    if (this != &src) {
        delete[] adj;

        V = src.V;
        E = src.E;
        adj = new std::vector<int>[src.V];
        for (int i = 0; i < src.V; i++) {
            adj[i] = src.adj[i];
        }
    }
    return *this;
}

Graph::Graph(Graph&& src) noexcept {
    adj = src.adj;
    V = src.V;
    E = src.E;

    src.adj = nullptr;
    src.V = 0;
    src.E = 0;
}

Graph& Graph::operator=(Graph&& src) noexcept {
    if (this != &src) {
        delete[] adj;

        adj = src.adj;
        V = src.V;
        E = src.E;

        src.adj = nullptr;
        src.V = 0;
        src.E = 0;
    }
    return *this;
}

void Graph::validate_vertex(int v) const {
    if (v < 0 || v >= V) {
        throw std::out_of_range("no such vertex");
    }
}

// An undirected edge goes into both lists. A self-loop
// (u == v) therefore appears twice in adj[v] and adds 2 to
// the degree of v.
void Graph::add_edge(int u, int v) {
    validate_vertex(u);
    validate_vertex(v);
    adj[u].push_back(v);
    adj[v].push_back(u);
    ++E;
}

int Graph::get_V() const {
    return V;
}

int Graph::get_E() const {
    return E;
}

const std::vector<int>& Graph::get_adj(int v) const {
    validate_vertex(v);
    return adj[v];
}
