#include "Digraph.h"

#include <fstream>
#include <stdexcept>

// A digraph with V vertices and no edges.
Digraph::Digraph(int V) {
    if (V < 0) {
        throw std::invalid_argument("negative vertex count");
    }
    this->V = V;
    adj = new std::vector<int>[V];
}

// A digraph read from a file, in the format of Graph. Each
// pair "u v" is an edge from u to v.
Digraph::Digraph(const char* file_path) {
    std::ifstream fs(file_path);
    if (!fs) {
        throw std::runtime_error("cannot open digraph file");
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

Digraph::~Digraph() {
    delete[] adj;
}

Digraph::Digraph(const Digraph& src) {
    V = src.V;
    E = src.E;
    adj = new std::vector<int>[src.V];

    for (int i = 0; i < src.V; i++) {
        adj[i] = src.adj[i];
    }
}

Digraph& Digraph::operator=(const Digraph& src) {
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

Digraph::Digraph(Digraph&& src) noexcept {
    adj = src.adj;
    V = src.V;
    E = src.E;

    src.adj = nullptr;
    src.V = 0;
    src.E = 0;
}

Digraph& Digraph::operator=(Digraph&& src) noexcept {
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

void Digraph::validate_vertex(int v) const {
    if (v < 0 || v >= V) {
        throw std::out_of_range("no such vertex");
    }
}

// A directed edge goes into one list only: the list of the
// vertex it leaves.
void Digraph::add_edge(int u, int v) {
    validate_vertex(u);
    validate_vertex(v);
    adj[u].push_back(v);
    ++E;
}

int Digraph::get_V() const {
    return V;
}

int Digraph::get_E() const {
    return E;
}

const std::vector<int>& Digraph::get_adj(int v) const {
    validate_vertex(v);
    return adj[v];
}

// The same vertices with every edge turned round: for each
// edge u -> v of this digraph, the reverse has v -> u.
Digraph Digraph::reverse() const {
    Digraph reverse(V);
    for (int u = 0; u < V; u++) {
        for (const int v : adj[u]) {
            reverse.add_edge(v, u);
        }
    }
    return reverse;
}
