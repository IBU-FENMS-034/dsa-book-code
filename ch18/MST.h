// A minimum spanning tree of an EdgeWeightedGraph, built by
// Prim's or by Kruskal's algorithm. For a graph that is not
// connected, kruskal builds a minimum spanning forest, and
// prim the minimum spanning tree of the component of 0.
#ifndef CH18_MST_H
#define CH18_MST_H

#include <ostream>
#include <vector>
#include "../ch12/BinaryHeap.h"
#include "../ch16/Edge.h"
#include "../ch16/EdgeWeightedGraph.h"

class MST {
private:
    std::vector<Edge> mst{};

    void visit(const EdgeWeightedGraph& graph,
               BinaryHeap<Edge>& min_heap,
               std::vector<bool>& visited, int v);

public:
    // Each replaces the edges of any earlier run. With a
    // trace stream, every edge taken from the priority queue
    // is printed, with what happened to it.
    void kruskal(const EdgeWeightedGraph& graph,
                 std::ostream* trace = nullptr);
    void prim(const EdgeWeightedGraph& graph,
              std::ostream* trace = nullptr);

    std::vector<Edge> get_edges() const;
    double get_weight() const;
};

#endif
