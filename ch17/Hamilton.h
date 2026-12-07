// Hamiltonian cycles of an undirected graph, by backtracking.
#ifndef CH17_HAMILTON_H
#define CH17_HAMILTON_H

#include <ostream>
#include <vector>
#include "../ch16/Graph.h"

namespace Hamilton {
// A Hamiltonian cycle as the list of its vertices, from
// vertex 0 back to vertex 0, or an empty list if the graph
// has none. With a trace stream, every path that has to be
// abandoned is printed to it.
std::vector<int> find_cycle(const Graph& graph,
                            std::ostream* trace = nullptr);
}

#endif
