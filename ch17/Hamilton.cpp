#include "Hamilton.h"

namespace Hamilton {
static void print_path(const std::vector<int>& path,
                       std::ostream* trace) {
    for (std::size_t i = 0; i < path.size(); i++) {
        *trace << (i > 0 ? " " : "") << path[i];
    }
}

// Tries to extend the path to a Hamiltonian cycle. Returns
// true if it succeeded, with the cycle's vertices in path;
// otherwise path is as it was on entry.
static bool extend(const Graph& graph, std::vector<int>& path,
                   std::vector<bool>& on_path,
                   std::ostream* trace) {
    const int u = path.back();
    if (static_cast<int>(path.size()) == graph.get_V()) {
        // Every vertex is on the path, so the cycle closes
        // if u is a neighbour of the start.
        for (const int v : graph.get_adj(u)) {
            if (v == path[0]) {
                path.push_back(v);
                return true;
            }
        }
        if (trace) {
            print_path(path, trace);
            *trace << ": no edge back to " << path[0] << "\n";
        }
        return false;
    }
    for (const int v : graph.get_adj(u)) {
        if (!on_path[v]) {
            path.push_back(v);
            on_path[v] = true;
            if (extend(graph, path, on_path, trace)) {
                return true;
            }
            path.pop_back();
            on_path[v] = false;
        }
    }
    if (trace) {
        print_path(path, trace);
        *trace << ": dead end\n";
    }
    return false;
}

std::vector<int> find_cycle(const Graph& graph,
                            std::ostream* trace) {
    // In a graph without parallel edges, a cycle has at
    // least three vertices.
    if (graph.get_V() < 3) {
        return {};
    }
    std::vector<int> path{0};
    std::vector<bool> on_path(graph.get_V(), false);
    on_path[0] = true;
    if (extend(graph, path, on_path, trace)) {
        return path;
    }
    return {};
}
}
