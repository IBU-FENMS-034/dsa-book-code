// The examples of Chapter 19: Dijkstra's algorithm on
// dijkstra.txt, what negative weights do to it on
// negative.txt, and the Floyd-Warshall algorithm on
// floyd.txt. The vertices 0, 1, 2, ... are printed as the
// letters A, B, C, ... The output is quoted in the chapter.
//
// Compile it with the classes of Chapter 16, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp
//       ../ch16/Edge.cpp ../ch16/EdgeWeightedGraph.cpp
//       EdgeWeightedDigraph.cpp ShortestPaths.cpp && ./demo
#include <iostream>
#include <string>
#include <vector>
#include "../ch16/EdgeWeightedGraph.h"
#include "EdgeWeightedDigraph.h"
#include "ShortestPaths.h"

const std::string NAMES = "ABCDE";

void print_path(const std::vector<int>& path) {
    for (std::size_t i = 0; i < path.size(); i++) {
        std::cout << (i ? " -> " : "") << NAMES[path[i]];
    }
    std::cout << "\n";
}

void print_table(const ShortestPaths::Paths& paths) {
    const int V = static_cast<int>(paths.dist.size());
    for (int v = 0; v < V; v++) {
        const int p = paths.prev[v];
        std::cout << NAMES[v] << "  " << paths.dist[v] << "  "
                  << (p == -1 ? '-' : NAMES[p]) << "\n";
    }
}

void dijkstra_demo() {
    // The example graph is undirected; every edge becomes
    // two directed edges.
    EdgeWeightedGraph undirected("dijkstra.txt");
    EdgeWeightedDigraph g(undirected);
    ShortestPaths::Paths paths =
        ShortestPaths::dijkstra(g, 0, &std::cout, NAMES);
    print_table(paths);
    std::cout << "path to C: ";
    print_path(ShortestPaths::path_to(paths, 0, 2));
}

void negative_demo() {
    EdgeWeightedDigraph g("negative.txt");
    ShortestPaths::Paths paths =
        ShortestPaths::dijkstra(g, 0, &std::cout, NAMES);
    std::cout << "Dijkstra:\n";
    print_table(paths);
    bool negative_cycle = false;
    paths = ShortestPaths::bellman_ford(g, 0, negative_cycle);
    std::cout << "Bellman-Ford:\n";
    print_table(paths);
    std::cout << "negative cycle: " << negative_cycle << "\n";
}

void floyd_demo() {
    EdgeWeightedDigraph g("floyd.txt");
    ShortestPaths::AllPairs all =
        ShortestPaths::floyd_warshall(g, &std::cout, NAMES);
    std::cout << "previous vertex:\n   ";
    for (int j = 0; j < g.get_V(); j++) {
        std::cout << "  " << NAMES[j];
    }
    std::cout << "\n";
    for (int i = 0; i < g.get_V(); i++) {
        std::cout << NAMES[i] << "  ";
        for (int j = 0; j < g.get_V(); j++) {
            const int p = all.prev[i][j];
            std::cout << "  " << (p == -1 ? '-' : NAMES[p]);
        }
        std::cout << "\n";
    }
    std::cout << "path from D to B: ";
    print_path(ShortestPaths::path_to(all, 3, 1));
    bool negative = ShortestPaths::has_negative_cycle(all);
    std::cout << "negative cycle: " << negative << "\n";

    // One undirected edge of negative weight is already a
    // negative cycle: A -> B -> A.
    EdgeWeightedGraph one(2);
    one.add_edge(0, 1, -1);
    EdgeWeightedDigraph both(one);
    all = ShortestPaths::floyd_warshall(both);
    std::cout << "undirected edge A-B of weight -1: diagonal "
              << all.dist[0][0] << " " << all.dist[1][1]
              << ", negative cycle: "
              << ShortestPaths::has_negative_cycle(all)
              << "\n";
}

int main() {
    dijkstra_demo();
    negative_demo();
    floyd_demo();
    return 0;
}
