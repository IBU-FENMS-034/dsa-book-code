// Depth-first and breadth-first search on the undirected
// Graph class of Chapter 16.
#ifndef CH18_GRAPH_SEARCH_H
#define CH18_GRAPH_SEARCH_H

#include <vector>
#include "../ch16/Graph.h"

namespace GraphSearch {
// The vertices that can be reached from v, in the order in
// which a recursive depth-first search visits them.
std::vector<int> dfs(const Graph& graph, int v);

// The same search with an explicit stack instead of
// recursion. It visits the vertices in the same order.
std::vector<int> dfs_stack(const Graph& graph, int v);

// The vertices that can be reached from v, in the order in
// which a breadth-first search visits them.
std::vector<int> bfs(const Graph& graph, int v);

// For every vertex w, the vertex before w on a path from v
// to w with the fewest edges, as breadth-first search finds
// it. The entry is -1 for v itself and for every vertex
// that cannot be reached from v.
std::vector<int> bfs_parents(const Graph& graph, int v);

// The path from v to w that bfs_parents describes, or an
// empty list if w cannot be reached.
std::vector<int> path_to(const std::vector<int>& parents,
                         int v, int w);

// For every vertex, the number of its connected component:
// 0 for the component of vertex 0, 1 for the next vertex
// not in it, and so on.
std::vector<int> components(const Graph& graph);
}

#endif
