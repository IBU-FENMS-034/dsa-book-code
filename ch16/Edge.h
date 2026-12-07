// One weighted edge between the vertices u and v. The
// relational operators compare edges by weight only, which
// is what the algorithms of Chapter 18 need when they sort
// edges.
#ifndef CH16_EDGE_H
#define CH16_EDGE_H

#include <ostream>

class Edge {
private:
    int u{};
    int v{};
    double weight{};

public:
    Edge() = default;
    Edge(int u, int v, double w);
    double get_weight() const;
    int get_u() const;
    int get_v() const;
    int other(int vertex) const;

    friend bool operator<(const Edge& e1, const Edge& e2) {
        return e1.weight < e2.weight;
    }
    friend bool operator>(const Edge& e1, const Edge& e2) {
        return e2 < e1;
    }
    friend bool operator<=(const Edge& e1, const Edge& e2) {
        return !(e1 > e2);
    }
    friend bool operator>=(const Edge& e1, const Edge& e2) {
        return !(e1 < e2);
    }
    friend bool operator==(const Edge& e1, const Edge& e2) {
        return e1.weight == e2.weight;
    }
    friend bool operator!=(const Edge& e1, const Edge& e2) {
        return !(e1 == e2);
    }
    friend std::ostream& operator<<(std::ostream& os,
                                    const Edge& edge);
};

#endif
