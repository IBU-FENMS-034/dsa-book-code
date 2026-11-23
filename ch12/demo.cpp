// The two short demos printed in Chapter 12: the book's BinaryHeap, and the
// standard library's priority queue on the same keys.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o demo demo.cpp && ./demo
#include <iostream>
#include <queue>
#include <vector>
#include <functional>
#include "BinaryHeap.h"

void binary_heap_demo() {
    BinaryHeap<int> heap;            // a max-heap
    heap.insert(4);
    heap.insert(10);
    heap.insert(-5);
    heap.insert(7);

    std::cout << "size " << heap.size()
              << ", peek " << heap.peek() << "\n";
    while (!heap.is_empty()) {
        std::cout << heap.poll() << " ";
    }
    std::cout << "\n";

    BinaryHeap<int> low({6, 3, 12, -5, 7}, false);
    while (!low.is_empty()) {
        std::cout << low.poll() << " ";
    }
    std::cout << "\n";
}

void std_priority_queue_demo() {
    std::priority_queue<int> high;   // a max-heap
    for (int x : {4, 10, -5, 7}) {
        high.push(x);
    }
    while (!high.empty()) {
        std::cout << high.top() << " ";
        high.pop();                  // pop() returns nothing
    }
    std::cout << "\n";

    std::priority_queue<int, std::vector<int>,
                        std::greater<int>> low;   // a min-heap
    for (int x : {6, 3, 12, -5, 7}) {
        low.push(x);
    }
    while (!low.empty()) {
        std::cout << low.top() << " ";
        low.pop();
    }
    std::cout << "\n";
}

int main() {
    binary_heap_demo();
    std_priority_queue_demo();
}
