// Shortest paths in an EdgeWeightedDigraph: Dijkstra's and
// the Bellman-Ford algorithm from one source, and the
// Floyd-Warshall algorithm between all pairs of vertices.
#ifndef CH19_SHORTEST_PATHS_H
#define CH19_SHORTEST_PATHS_H

#include <limits>
#include <ostream>
#include <string>
#include <vector>
#include "EdgeWeightedDigraph.h"

namespace ShortestPaths {
const double INF = std::numeric_limits<double>::infinity();

// The answer from one source s. dist[v] is the length of a
// shortest path from s to v, or INF if there is no path, and
// prev[v] is the vertex before v on that path, or -1 for s
// and for the vertices that cannot be reached.
struct Paths {
    std::vector<double> dist;
    std::vector<int> prev;
};

// The answer between all pairs: dist[u][v] and prev[u][v]
// mean what dist[v] and prev[v] mean for the source u.
struct AllPairs {
    std::vector<std::vector<double>> dist;
    std::vector<std::vector<int>> prev;
};

// Dijkstra's algorithm. The weights must not be negative.
// With a trace stream, every step is printed; names, if it
// is not empty, gives a one-letter name to every vertex.
Paths dijkstra(const EdgeWeightedDigraph& graph, int s,
               std::ostream* trace = nullptr,
               const std::string& names = "");

// The Bellman-Ford algorithm. Negative weights are allowed.
// negative_cycle is set to true if a cycle of negative
// length can be reached from s; dist is then meaningless.
Paths bellman_ford(const EdgeWeightedDigraph& graph, int s,
                   bool& negative_cycle);

// The Floyd-Warshall algorithm. With a trace stream, the
// distance matrix is printed after every intermediate.
AllPairs floyd_warshall(const EdgeWeightedDigraph& graph,
                        std::ostream* trace = nullptr,
                        const std::string& names = "");

// True if the graph has a cycle of negative length, which
// shows up as a negative entry on the diagonal.
bool has_negative_cycle(const AllPairs& all);

// The vertices of the shortest path from s to v, read
// backwards from prev, or an empty list if there is none.
std::vector<int> path_to(const Paths& paths, int s, int v);
std::vector<int> path_to(const AllPairs& all, int u, int v);
}

#endif
