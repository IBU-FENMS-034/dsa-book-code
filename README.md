# Data Structures and Algorithms: A C++ Approach

This is the code for the book *Data Structures and Algorithms: A C++ Approach*
by Aldin Kovačević. Every listing printed in the book is copied from a file in
this repository, and every table of measured times comes from one of the
`experiments.cpp` programs here, so you can run them on your own machine and
compare.

There is one folder per chapter. When the book names a file such as
`code/ch03/LinkedList.tpp`, that is `ch03/LinkedList.tpp` here.

| Folder | Chapter |
|---|---|
| `ch01` | Introduction |
| `ch02` | A C++ Primer |
| `ch03` | Linked Lists |
| `ch04` | Stacks and Queues |
| `ch05` | Analysis of Algorithms |
| `ch06` | Search Algorithms |
| `ch07` | Elementary Sorts |
| `ch08` | Merge Sort |
| `ch09` | Quick Sort |
| `ch10` | Radix Sort and Counting Sort |
| `ch11` | Trees |
| `ch12` | Binary Heaps |
| `ch13` | Binary Search Trees |
| `ch14` | Balanced Search Trees |
| `ch15` | Red-Black Trees |
| `ch16` | Graphs |
| `ch17` | Euler Trails and Hamiltonian Cycles |
| `ch18` | Graph Search and Minimum Spanning Trees |
| `ch19` | Shortest Paths |

Chapter 11 uses the queue from Chapter 4 (`#include "../ch04/Queue.h"`), and
the experiments of Chapter 14 use the tree from Chapter 13, and the tests and
experiments of Chapter 15 use the trees from Chapters 13 and 14, so keep the folders
side by side, as they are here.

## Running the code

You need a C++17 compiler: `g++`, `clang++`, or the one that comes with Visual
Studio or Xcode. Nothing else is required, except CMake for Chapter 2, which
uses it as its example.

Each chapter has a `tests.cpp` that checks every listing in that chapter. The
first lines of every program say how to compile it. For example:

```sh
cd ch03
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
```

Chapter 2 has a second source file, so it is compiled with both:

```sh
cd ch02
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp Student.cpp && ./tests
```

Chapter 16 splits each class into a header and a source file in the same way,
so its programs are compiled with all four source files. Chapter 17 uses the
`Graph` class of Chapter 16, so its programs are compiled with
`../ch16/Graph.cpp` as well:

```sh
cd ch16
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp Graph.cpp Digraph.cpp \
    Edge.cpp EdgeWeightedGraph.cpp && ./tests
cd ../ch17
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp ../ch16/Graph.cpp \
    Euler.cpp Hamilton.cpp && ./tests
```

Chapters 18 and 19 build on Chapter 16 too, and on the stack and queue of
Chapter 4 and the heap of Chapter 12, which they include from their folders.
Chapter 18 is compiled with three source files of Chapter 16, and Chapter 19
with two:

```sh
cd ../ch18
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp ../ch16/Graph.cpp \
    ../ch16/Edge.cpp ../ch16/EdgeWeightedGraph.cpp GraphSearch.cpp \
    UnionFind.cpp MST.cpp && ./tests
cd ../ch19
c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp ../ch16/Edge.cpp \
    ../ch16/EdgeWeightedGraph.cpp EdgeWeightedDigraph.cpp \
    ShortestPaths.cpp && ./tests
```

Run the Chapter 16 to 19 programs from inside their folders, because they read
their graphs from the `.txt` files there.

To run the tests of every chapter at once:

```sh
for d in ch*/; do
  (cd "$d" && c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp \
     $( [ -f Student.cpp ] && echo Student.cpp ) \
     $( [ -f Graph.cpp ] && echo Graph.cpp Digraph.cpp Edge.cpp \
          EdgeWeightedGraph.cpp ) \
     $( [ -f Euler.cpp ] && echo ../ch16/Graph.cpp Euler.cpp Hamilton.cpp ) \
     $( [ -f MST.cpp ] && echo ../ch16/Graph.cpp ../ch16/Edge.cpp \
          ../ch16/EdgeWeightedGraph.cpp GraphSearch.cpp UnionFind.cpp \
          MST.cpp ) \
     $( [ -f ShortestPaths.cpp ] && echo ../ch16/Edge.cpp \
          ../ch16/EdgeWeightedGraph.cpp EdgeWeightedDigraph.cpp \
          ShortestPaths.cpp ) \
     && ./tests)
done
```

The `experiments.cpp` programs produce the measured tables in the book. Your
times will differ from the printed ones, because they depend on the machine,
but the way they grow with the input size will not.

## A note on the exercises

Some exercises at the end of a chapter ask you to write code that is already
here. `ch03/DoublyLinkedList.tpp`, for example, is one solution to the doubly
linked list exercise in Chapter 3, and `ch03/doubly_tests.cpp` checks it. Write
your own version first, then compare.

This repository is published from the book's sources. Corrections go into the
book first and then appear here.
