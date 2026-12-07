// A directed graph with vertices 0 to V - 1. adj[v] holds the
// vertices that the edges leaving v point to.
#ifndef CH16_DIGRAPH_H
#define CH16_DIGRAPH_H

#include <vector>

class Digraph {
private:
    int V{};
    int E{};
    std::vector<int>* adj{};

    void validate_vertex(int v) const;

public:
    explicit Digraph(int V);
    explicit Digraph(const char* file_path);
    Digraph(const Digraph& src);
    Digraph& operator=(const Digraph& src);
    Digraph(Digraph&& src) noexcept;
    Digraph& operator=(Digraph&& src) noexcept;
    ~Digraph();

    void add_edge(int u, int v);
    int get_V() const;
    int get_E() const;
    const std::vector<int>& get_adj(int v) const;
    Digraph reverse() const;
};

#endif
