#include "UnionFind.h"

#include <stdexcept>

// Every element starts in a set of its own, as its own
// representative.
UnionFind::UnionFind(int n) {
    if (n < 0) {
        throw std::invalid_argument("negative size");
    }
    sets.resize(n);
    for (int i = 0; i < n; i++) {
        sets[i] = i;
    }
}

// The representative of the set that holds u.
int UnionFind::find(int u) const {
    return sets.at(u);
}

// Adds the set of u to the set of v: every element whose
// representative is root_u gets root_v instead.
void UnionFind::unite(int u, int v) {
    const int root_u = find(u);
    const int root_v = find(v);
    for (int& s : sets) {
        if (s == root_u) {
            s = root_v;
        }
    }
}

bool UnionFind::connected(int u, int v) const {
    return find(u) == find(v);
}
