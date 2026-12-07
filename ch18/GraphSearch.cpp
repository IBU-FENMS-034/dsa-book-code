#include "GraphSearch.h"

#include "../ch04/Queue.h"
#include "../ch04/Stack.h"

namespace GraphSearch {

// Visits v, and then every unmarked neighbour of v in the
// order of its list, each one with a recursive call.
static void dfs(const Graph& graph, int v,
                std::vector<int>& vertices,
                std::vector<bool>& marked) {
    marked[v] = true;
    vertices.push_back(v);
    for (const int u : graph.get_adj(v)) {
        if (!marked[u]) {
            dfs(graph, u, vertices, marked);
        }
    }
}

std::vector<int> dfs(const Graph& graph, int v) {
    std::vector<bool> marked(graph.get_V(), false);
    std::vector<int> vertices;
    dfs(graph, v, vertices, marked);
    return vertices;
}

std::vector<int> dfs_stack(const Graph& graph, int v) {
    std::vector<bool> marked(graph.get_V(), false);
    std::vector<int> vertices;
    Stack<int> stack;
    stack.push(v);
    while (!stack.is_empty()) {
        const int u = stack.pop();
        if (marked[u]) {
            continue;       // reached again before its turn
        }
        marked[u] = true;
        vertices.push_back(u);
        // Push the neighbours backwards, so that the first
        // one in the list is on top and is visited next.
        const std::vector<int>& adj = graph.get_adj(u);
        for (int i = static_cast<int>(adj.size()) - 1; i >= 0;
             i--) {
            if (!marked[adj[i]]) {
                stack.push(adj[i]);
            }
        }
    }
    return vertices;
}

std::vector<int> bfs(const Graph& graph, int v) {
    std::vector<bool> marked(graph.get_V(), false);
    std::vector<int> vertices;
    Queue<int> queue;
    marked[v] = true;
    queue.enqueue(v);
    while (!queue.is_empty()) {
        const int u = queue.dequeue();
        vertices.push_back(u);
        for (const int w : graph.get_adj(u)) {
            if (!marked[w]) {
                marked[w] = true;
                queue.enqueue(w);
            }
        }
    }
    return vertices;
}

std::vector<int> bfs_parents(const Graph& graph, int v) {
    std::vector<bool> marked(graph.get_V(), false);
    std::vector<int> parents(graph.get_V(), -1);
    Queue<int> queue;
    marked[v] = true;
    queue.enqueue(v);
    while (!queue.is_empty()) {
        const int u = queue.dequeue();
        for (const int w : graph.get_adj(u)) {
            if (!marked[w]) {
                marked[w] = true;
                parents[w] = u;     // w is reached from u
                queue.enqueue(w);
            }
        }
    }
    return parents;
}

std::vector<int> path_to(const std::vector<int>& parents,
                         int v, int w) {
    if (w != v && parents[w] == -1) {
        return {};
    }
    std::vector<int> path;
    for (int x = w; x != v; x = parents[x]) {
        path.push_back(x);
    }
    path.push_back(v);
    // The walk went from w back to v, so turn it around.
    std::vector<int> forward(path.rbegin(), path.rend());
    return forward;
}

std::vector<int> components(const Graph& graph) {
    // One marked array for all the searches, so that every
    // vertex and every edge is looked at once in total.
    std::vector<bool> marked(graph.get_V(), false);
    std::vector<int> id(graph.get_V(), -1);
    int count = 0;
    for (int v = 0; v < graph.get_V(); v++) {
        if (!marked[v]) {
            std::vector<int> reached;
            dfs(graph, v, reached, marked);
            for (const int w : reached) {
                id[w] = count;
            }
            count++;
        }
    }
    return id;
}

}
