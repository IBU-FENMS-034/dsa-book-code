// The graph classes of Chapter 16 on the small files in this
// folder. The output is quoted in the chapter.
//
// Compile it with the four class files, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp
//       Graph.cpp Digraph.cpp Edge.cpp EdgeWeightedGraph.cpp
//       && ./demo
#include <iostream>
#include "Digraph.h"
#include "EdgeWeightedGraph.h"
#include "Graph.h"

void print_list(const std::vector<int>& list) {
    for (const int w : list) {
        std::cout << " " << w;
    }
    std::cout << "\n";
}

void graph_demo() {
    Graph g("graph.txt");
    std::cout << "V = " << g.get_V() << ", E = " << g.get_E()
              << "\n";
    int degrees = 0;
    for (int v = 0; v < g.get_V(); v++) {
        std::cout << v << ":";
        print_list(g.get_adj(v));
        degrees += g.get_adj(v).size();
    }
    std::cout << "sum of degrees = " << degrees << "\n";
}

void digraph_demo() {
    Digraph d("digraph.txt");
    Digraph r = d.reverse();
    std::cout << "V = " << d.get_V() << ", E = " << d.get_E()
              << "\n";
    for (int v = 0; v < d.get_V(); v++) {
        std::cout << v << " out:";
        print_list(d.get_adj(v));
        std::cout << v << " in: ";
        print_list(r.get_adj(v));
    }
}

void weighted_demo() {
    EdgeWeightedGraph ewg("weighted.txt");
    std::cout << "V = " << ewg.get_V() << ", E = "
              << ewg.get_E() << "\n";
    std::cout << "edges at 3:";
    for (const Edge& e : ewg.get_adj(3)) {
        std::cout << " " << e;
    }
    std::cout << "\nall edges:\n";
    for (const Edge& e : ewg.get_all_edges()) {
        std::cout << e << "\n";
    }
}

int main() {
    graph_demo();
    std::cout << "\n";
    digraph_demo();
    std::cout << "\n";
    weighted_demo();
}
