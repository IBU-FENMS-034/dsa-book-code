#include "EdgeWeightedGraph.h"

#include <fstream>
#include <stdexcept>

// An edge-weighted graph with V vertices and no edges.
EdgeWeightedGraph::EdgeWeightedGraph(int V) {
    if (V < 0) {
        throw std::invalid_argument("negative vertex count");
    }
    this->V = V;
    adj = new std::vector<Edge>[V];
}

// Read from a file like Graph's, except that every edge line
// has a third number, the weight: "u v w".
EdgeWeightedGraph::EdgeWeightedGraph(const char* file_path) {
    std::ifstream fs(file_path);
    if (!fs) {
        throw std::runtime_error("cannot open graph file");
    }
    int E{0};
    fs >> this->V;
    fs >> E;
    adj = new std::vector<Edge>[V];

    for (int i = 0; i < E; i++) {
        int u, v;
        double w;
        fs >> u >> v >> w;
        add_edge(u, v, w);
    }
}

EdgeWeightedGraph::~EdgeWeightedGraph() {
    delete[] adj;
}

EdgeWeightedGraph::EdgeWeightedGraph(
    const EdgeWeightedGraph& src) {
    V = src.V;
    E = src.E;
    adj = new std::vector<Edge>[src.V];

    for (int i = 0; i < src.V; i++) {
        adj[i] = src.adj[i];
    }
}

EdgeWeightedGraph& EdgeWeightedGraph::operator=(
    const EdgeWeightedGraph& src) {
    if (this != &src) {
        delete[] adj;

        V = src.V;
        E = src.E;
        adj = new std::vector<Edge>[src.V];
        for (int i = 0; i < src.V; i++) {
            adj[i] = src.adj[i];
        }
    }
    return *this;
}

EdgeWeightedGraph::EdgeWeightedGraph(
    EdgeWeightedGraph&& src) noexcept {
    adj = src.adj;
    V = src.V;
    E = src.E;

    src.adj = nullptr;
    src.V = 0;
    src.E = 0;
}

EdgeWeightedGraph& EdgeWeightedGraph::operator=(
    EdgeWeightedGraph&& src) noexcept {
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

void EdgeWeightedGraph::validate_vertex(int v) const {
    if (v < 0 || v >= V) {
        throw std::out_of_range("no such vertex");
    }
}

// The edge goes into both lists, once as seen from u and
// once as seen from v. A self-loop goes into adj[u] twice.
void EdgeWeightedGraph::add_edge(int u, int v, double w) {
    validate_vertex(u);
    validate_vertex(v);
    adj[u].push_back(Edge(u, v, w));
    adj[v].push_back(Edge(v, u, w));
    ++E;
}

int EdgeWeightedGraph::get_V() const {
    return V;
}

int EdgeWeightedGraph::get_E() const {
    return E;
}

const std::vector<Edge>& EdgeWeightedGraph::get_adj(
    int v) const {
    validate_vertex(v);
    return adj[v];
}

// Every edge once. An edge u-v with u != v is in two lists,
// so it is taken only from the list of its smaller endpoint.
// A self-loop is in one list twice, so every second copy is
// taken.
std::vector<Edge> EdgeWeightedGraph::get_all_edges() const {
    std::vector<Edge> edges;
    for (int v = 0; v < V; v++) {
        int self_loops = 0;
        for (const Edge& e : adj[v]) {
            if (e.other(v) > v) {
                edges.push_back(e);
            } else if (e.other(v) == v) {
                if (self_loops % 2 == 0) {
                    edges.push_back(e);
                }
                self_loops++;
            }
        }
    }
    return edges;
}
