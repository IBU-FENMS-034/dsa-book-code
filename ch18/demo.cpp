// The examples of Chapter 18: depth-first and breadth-first
// search on search.txt, and Prim's and Kruskal's algorithms
// on mst.txt. The output is quoted in the chapter.
//
// Compile it with the classes of Chapter 16, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp
//       ../ch16/Graph.cpp ../ch16/Edge.cpp
//       ../ch16/EdgeWeightedGraph.cpp GraphSearch.cpp
//       UnionFind.cpp MST.cpp && ./demo
#include <iostream>
#include <vector>
#include "../ch16/EdgeWeightedGraph.h"
#include "../ch16/Graph.h"
#include "GraphSearch.h"
#include "MST.h"
#include "UnionFind.h"

void print_list(const char* title,
                const std::vector<int>& list) {
    std::cout << title << ":";
    for (const int v : list) {
        std::cout << " " << v;
    }
    std::cout << "\n";
}

void search_demo() {
    Graph g("search.txt");
    print_list("dfs from 1", GraphSearch::dfs(g, 1));
    print_list("dfs with a stack",
               GraphSearch::dfs_stack(g, 1));
    print_list("bfs from 1", GraphSearch::bfs(g, 1));

    std::vector<int> parents = GraphSearch::bfs_parents(g, 1);
    print_list("parents", parents);
    print_list("path from 1 to 6",
               GraphSearch::path_to(parents, 1, 6));
    print_list("components", GraphSearch::components(g));
}

void union_find_demo() {
    // The example of union-find in this chapter.
    UnionFind uf(10);
    uf.unite(2, 1);
    uf.unite(4, 3);
    uf.unite(8, 4);
    uf.unite(9, 3);
    uf.unite(6, 5);
    std::vector<int> sets;
    for (int i = 0; i < 10; i++) {
        sets.push_back(uf.find(i));
    }
    print_list("sets", sets);
    std::cout << "3 and 8 connected: " << uf.connected(3, 8)
              << ", 2 and 9 connected: " << uf.connected(2, 9)
              << "\n";
    uf.unite(5, 2);
    sets.clear();
    for (int i = 0; i < 10; i++) {
        sets.push_back(uf.find(i));
    }
    print_list("after unite(5, 2)", sets);
}

void mst_demo() {
    EdgeWeightedGraph ewg("mst.txt");
    MST mst;
    std::cout << "Prim's algorithm:\n";
    mst.prim(ewg, &std::cout);
    std::cout << "MST weight: " << mst.get_weight() << "\n";
    std::cout << "Kruskal's algorithm:\n";
    mst.kruskal(ewg, &std::cout);
    std::cout << "MST weight: " << mst.get_weight() << "\n";
}

int main() {
    search_demo();
    union_find_demo();
    mst_demo();
    return 0;
}
