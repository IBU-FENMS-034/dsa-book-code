// The Euler and Hamilton examples of Chapter 17, on the
// Graph class of Chapter 16. The output is quoted in the
// chapter.
//
// Compile it with Chapter 16's Graph, on one line:
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp
//       ../ch16/Graph.cpp Euler.cpp Hamilton.cpp && ./demo
#include <iostream>
#include <sstream>
#include <string>
#include "../ch16/Graph.h"
#include "Euler.h"
#include "Hamilton.h"

void print_list(const std::vector<int>& list) {
    for (const int w : list) {
        std::cout << " " << w;
    }
    std::cout << "\n";
}

// The Fleury example names its vertices A to F, which are the
// vertices 0 to 5 of fleury.txt.
std::string letters(const std::string& s) {
    std::string out;
    for (const char c : s) {
        bool digit = c >= '0' && c <= '5';
        out += digit ? static_cast<char>('A' + (c - '0')) : c;
    }
    return out;
}

void euler_demo() {
    // The seven bridges: 0 is the island, 1 the north bank,
    // 2 the south bank and 3 the land to the east.
    Graph bridges(4);
    bridges.add_edge(0, 1);
    bridges.add_edge(0, 1);
    bridges.add_edge(0, 2);
    bridges.add_edge(0, 2);
    bridges.add_edge(0, 3);
    bridges.add_edge(1, 3);
    bridges.add_edge(2, 3);
    std::cout << "Koenigsberg: "
              << Euler::check_if_eulerian(bridges) << "\n";

    Graph g("fleury.txt");
    std::cout << "fleury.txt: " << Euler::check_if_eulerian(g)
              << "\n";
    std::ostringstream trace;
    std::vector<int> trail = Euler::fleury(g, 5, &trace);
    std::cout << letters(trace.str());
    std::string text;
    for (const int v : trail) {
        text += std::to_string(v) + " ";
    }
    std::cout << "trail: " << letters(text) << "\n";
}

void hamilton_demo() {
    Graph g("hamilton.txt");
    std::vector<int> cycle = Hamilton::find_cycle(g, &std::cout);
    std::cout << "cycle:";
    print_list(cycle);

    // The Petersen graph: an outer 5-cycle, an inner 5-cycle
    // that skips every other vertex, and five spokes.
    Graph petersen(10);
    for (int i = 0; i < 5; i++) {
        petersen.add_edge(i, (i + 1) % 5);
        petersen.add_edge(5 + i, 5 + (i + 2) % 5);
        petersen.add_edge(i, 5 + i);
    }
    std::ostringstream trace;
    cycle = Hamilton::find_cycle(petersen, &trace);
    int lines = 0;
    for (const char c : trace.str()) {
        lines += c == '\n';
    }
    std::cout << "Petersen: " << cycle.size() << " vertices, "
              << lines << " abandoned paths\n";
}

int main() {
    euler_demo();
    std::cout << "\n";
    hamilton_demo();
}
