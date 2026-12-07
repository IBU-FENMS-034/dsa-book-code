// Euler trails and Euler circuits of an undirected graph.
#ifndef CH17_EULER_H
#define CH17_EULER_H

#include <ostream>
#include <vector>
#include "../ch16/Graph.h"

namespace Euler {
// 2 if the graph has an Euler circuit (it is Eulerian),
// 1 if it has an Euler trail but no circuit (it is
// semi-Eulerian), and 0 if it has neither.
int check_if_eulerian(const Graph& graph);

// An Euler trail or circuit found by Fleury's algorithm,
// as the vertices it visits in order, starting at start.
// With a trace stream, every choice is printed to it.
std::vector<int> fleury(const Graph& graph, int start,
                        std::ostream* trace = nullptr);
}

#endif
