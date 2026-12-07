// A union-find (disjoint-set) structure over the elements
// 0 to n - 1. sets[i] is the representative of the set that
// holds i, so find is one array access, and unite rewrites
// every entry of one of the two sets.
#ifndef CH18_UNION_FIND_H
#define CH18_UNION_FIND_H

#include <vector>

class UnionFind {
private:
    std::vector<int> sets;

public:
    explicit UnionFind(int n);

    int find(int u) const;
    void unite(int u, int v);
    bool connected(int u, int v) const;
};

#endif
