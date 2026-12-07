#include "Edge.h"

#include <stdexcept>

Edge::Edge(int u, int v, double w) {
    this->u = u;
    this->v = v;
    this->weight = w;
}

double Edge::get_weight() const {
    return weight;
}

int Edge::get_u() const {
    return u;
}

int Edge::get_v() const {
    return v;
}

// The endpoint that is not the given one. A program that
// walks the adjacency list of x calls e.other(x) to find
// where e goes.
int Edge::other(int vertex) const {
    if (vertex == u) {
        return v;
    } else if (vertex == v) {
        return u;
    } else {
        throw std::invalid_argument("Inconsistent edge");
    }
}

// Prints the edge as [(u,v): weight].
std::ostream& operator<<(std::ostream& os, const Edge& edge) {
    os << "[(" << edge.u << "," << edge.v << "): "
       << edge.weight << "]";
    return os;
}
