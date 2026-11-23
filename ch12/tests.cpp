// Chapter 12 verification suite. The heap is checked against a sorted
// reference on long random runs of insertions and removals, as a max-heap and
// as a min-heap; the Rule of Five is checked on both kinds; heapsort is checked
// on every shape of input the chapter mentions; and the counting claims are
// checked by counting: the facts about complete trees from Chapter 11 that the
// heap relies on (the index formulas, the height), and the cost of building a
// heap in both ways.
//
//   c++ -std=c++17 -Wall -Wextra -O2 -o tests tests.cpp && ./tests
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <memory>
#include <random>
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <cmath>
#include "BinaryHeap.h"
#include "HeapSort.h"

static int checks = 0;
static int failures = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

// A key that counts its comparisons and its copies. HeapSort::swap makes one
// copy per exchange, and nothing else in heapsort copies, so the copy count is
// the number of exchanges.
struct Counted {
    int v{0};
    static long long compares;
    static long long copies;
    Counted() = default;
    explicit Counted(int x) : v(x) {}
    Counted(const Counted& o) : v(o.v) { copies++; }
    Counted& operator=(const Counted& o) = default;
    bool operator<(const Counted& o) const {
        compares++;
        return v < o.v;
    }
};
long long Counted::compares = 0;
long long Counted::copies = 0;

static int floor_lg(long long n) {
    int d = 0;
    while (n > 1) {
        n /= 2;
        d++;
    }
    return d;
}

static int popcount(int n) {
    int c = 0;
    while (n) {
        c += n & 1;
        n >>= 1;
    }
    return c;
}

// Five shapes of input, so a bug that only shows on one of them cannot hide.
static std::vector<int> make(int len, int kind, std::mt19937& rng) {
    std::vector<int> v(len);
    for (int i = 0; i < len; i++) {
        if (kind == 0) {
            v[i] = (int) (rng() % 1000);
        } else if (kind == 1) {
            v[i] = i;
        } else if (kind == 2) {
            v[i] = len - i;
        } else if (kind == 3) {
            v[i] = 7;
        } else {
            v[i] = (int) (rng() % 3);
        }
    }
    return v;
}

// Drains a heap, so it takes its argument by value: draining a copy also
// exercises the copy constructor.
template<typename Data>
static std::vector<Data> drain(BinaryHeap<Data> heap) {
    std::vector<Data> out;
    while (!heap.is_empty()) {
        out.push_back(heap.poll());
    }
    return out;
}

// One long random run of insertions and removals, checked operation by
// operation against a multiset, which is always sorted.
static void random_run(bool is_max, int steps, std::mt19937& rng) {
    BinaryHeap<int> heap(is_max);
    std::multiset<int> ref;
    bool ok = true;
    for (int s = 0; s < steps && ok; s++) {
        // Insert a little more often than remove, so the heap grows through
        // several resizes and then drains back through the shrinks.
        bool insert = ref.empty() || (s < steps / 2 ? rng() % 3 != 0
                                                    : rng() % 3 == 0);
        if (insert) {
            int x = (int) (rng() % 500);
            heap.insert(x);
            ref.insert(x);
        } else {
            int want = is_max ? *ref.rbegin() : *ref.begin();
            ok = ok && heap.peek() == want;
            ok = ok && heap.poll() == want;
            ref.erase(is_max ? std::prev(ref.end()) : ref.begin());
        }
        ok = ok && heap.size() == (int) ref.size();
    }
    while (ok && !ref.empty()) {
        int want = is_max ? *ref.rbegin() : *ref.begin();
        ok = heap.poll() == want;
        ref.erase(is_max ? std::prev(ref.end()) : ref.begin());
    }
    check(ok && heap.is_empty(),
          std::string(is_max ? "max" : "min") + "-heap agrees with a multiset");
}

int main() {
    std::cout << "Chapter 12 verification suite\n\n";
    std::mt19937 rng(911);

    // ------------------------------------------- the array representation --
    // Number a complete tree level by level from 1: level d starts at 2^d.
    // The children of the j-th node of level d are the 2j-th and (2j+1)-th of
    // level d + 1, and the parent of k is k / 2.
    {
        bool ok = true;
        for (int d = 0; d < 12; d++) {
            for (int j = 0; j < (1 << d); j++) {
                int k = (1 << d) + j;
                int left = (1 << (d + 1)) + 2 * j;
                ok = ok && left == 2 * k && left + 1 == 2 * k + 1;
                ok = ok && left / 2 == k && (left + 1) / 2 == k;
            }
        }
        check(ok, "children of k are 2k and 2k + 1, parent is k / 2");

        // Zero-based, the same tree: children 2i + 1 and 2i + 2.
        ok = true;
        for (int k = 1; k < 5000; k++) {
            int i = k - 1;
            ok = ok && 2 * k - 1 == 2 * i + 1 && 2 * k + 1 - 1 == 2 * i + 2;
            // The root has no parent, in either numbering.
            ok = ok && (k == 1 || (k / 2) - 1 == (i - 1) / 2);
        }
        check(ok, "zero-based formulas agree with the one-based ones");
    }

    // ------------------------------------- height of a complete binary tree --
    // The deepest node of a complete tree of N nodes is node N, at depth
    // floor(lg N), and a tree of height h holds from 2^h to 2^(h+1) - 1 nodes.
    {
        bool ok = true;
        for (int n = 1; n <= 100000; n++) {
            int depth = 0;
            for (int k = n; k > 1; k /= 2) {
                depth++;
            }
            ok = ok && depth == floor_lg(n);
            ok = ok && (1 << depth) <= n && n <= (1 << (depth + 1)) - 1;
        }
        check(ok, "complete tree of N nodes has height floor(lg N)");
        check(floor_lg(12) == 3, "twelve nodes, height 3");
    }

    // ------------------------------------------ the sum of all the heights --
    // Bottom-up construction sinks every node at most its own height, so its
    // cost is bounded by the sum of the heights, which is N - (ones in N).
    {
        bool ok = true;
        for (int n = 1; n <= 5000; n++) {
            long long sum = 0;
            for (int k = 1; k <= n; k++) {
                int h = 0;
                for (int c = k; 2 * c <= n; c *= 2) {
                    h++;
                }
                sum += h;
            }
            ok = ok && sum == n - popcount(n);
        }
        check(ok, "sum of heights is N minus the number of 1 bits in N");
    }

    // -------------------------------------------- the demo, max and min ----
    {
        BinaryHeap<int> heap;
        heap.insert(4);
        heap.insert(10);
        heap.insert(-5);
        heap.insert(7);
        check(heap.size() == 4 && !heap.is_empty(), "demo: four elements");
        check(heap.peek() == 10, "demo: peek is 10");
        check(heap.poll() == 10 && heap.poll() == 7 && heap.poll() == 4,
              "demo: 10, 7, 4");
        check(heap.size() == 1 && heap.poll() == -5 && heap.is_empty(),
              "demo: then -5, and empty");

        BinaryHeap<int> heap2{6, 3, 12, -5, 7};
        check(heap2.size() == 5 && heap2.poll() == 12 && heap2.poll() == 7,
              "initializer list: 12, then 7");

        BinaryHeap<int> low(false);
        low.insert(4);
        low.insert(10);
        low.insert(-5);
        low.insert(7);
        check(low.peek() == -5, "min demo: peek is -5");
        check((drain(low) == std::vector<int>{-5, 4, 7, 10}),
              "min demo: ascending");
        BinaryHeap<int> low2({6, 3, 12, -5, 7}, false);
        check((drain(low2) == std::vector<int>{-5, 3, 6, 7, 12}),
              "min initializer list: ascending");
    }

    // ------------------------------------------------- long random runs ----
    for (int run = 0; run < 20; run++) {
        random_run(true, 4000, rng);
        random_run(false, 4000, rng);
    }

    // ------------------------------------------------- other key types -----
    {
        BinaryHeap<std::string> words{"apple", "banana", "grape", "peach"};
        check((drain(words) == std::vector<std::string>{
                   "peach", "grape", "banana", "apple"}),
              "strings, max-heap");
        BinaryHeap<double> reals({3.5, 1.2, 4.8, 2.9}, false);
        check((drain(reals) == std::vector<double>{1.2, 2.9, 3.5, 4.8}),
              "doubles, min-heap");
        BinaryHeap<int> dup;
        for (int x : {10, 20, 20, 30, 30}) {
            dup.insert(x);
        }
        check((drain(dup) == std::vector<int>{30, 30, 20, 20, 10}),
              "duplicates come out once each");
        BinaryHeap<int> none{};
        check(none.is_empty(), "an empty initializer list gives an empty heap");
        none.insert(3);
        check(none.peek() == 3, "and it accepts an insert");
    }

    // ------------------------------------------------- empty heap ----------
    {
        BinaryHeap<int> heap;
        bool threw = false;
        try {
            heap.poll();
        } catch (const std::out_of_range&) {
            threw = true;
        }
        check(threw && heap.size() == 0, "poll on an empty heap throws");
        threw = false;
        try {
            heap.peek();
        } catch (const std::out_of_range&) {
            threw = true;
        }
        check(threw, "peek on an empty heap throws");
    }

    // ------------------------------------------------- copy semantics ------
    // A copy of a min-heap must still be a min-heap. Without copying
    // is_max_heap, the copy polls 1 8 6 5 3.
    {
        BinaryHeap<int> low({5, 3, 8, 1, 6}, false);
        BinaryHeap<int> copy(low);
        check((drain(copy) == std::vector<int>{1, 3, 5, 6, 8}),
              "copy of a min-heap is a min-heap");
        check(low.size() == 5, "copying leaves the original alone");

        BinaryHeap<int> high{9, 9, 9};
        high = low;
        check((drain(high) == std::vector<int>{1, 3, 5, 6, 8}),
              "copy assignment carries the kind of heap");

        BinaryHeap<int> a{1, 2, 3};
        BinaryHeap<int> b(a);
        b.insert(10);
        check(a.peek() == 3 && b.peek() == 10, "a copy is independent");

        BinaryHeap<int>& same = a;
        a = same;
        check((drain(a) == std::vector<int>{3, 2, 1}), "self-assignment");
    }

    // ------------------------------------------------- move semantics ------
    {
        BinaryHeap<int> low({5, 3, 8}, false);
        BinaryHeap<int> moved(std::move(low));
        check((drain(moved) == std::vector<int>{3, 5, 8}),
              "move constructor keeps the kind of heap");
        // The moved-from heap is empty, and it can be used again.
        check(low.is_empty() && low.size() == 0, "moved-from heap is empty");
        low.insert(7);
        low.insert(2);
        check(low.peek() == 2 && low.size() == 2,
              "moved-from heap accepts inserts");

        BinaryHeap<int> target{100, 200};
        BinaryHeap<int> src{4, 5, 6};
        target = std::move(src);
        check((drain(target) == std::vector<int>{6, 5, 4}), "move assignment");
        src.insert(1);
        check(src.poll() == 1, "moved-from by assignment is usable");
    }

    // -------------------------------------------- growing and shrinking ----
    {
        BinaryHeap<int> heap;
        bool ok = true;
        for (int round = 0; round < 3; round++) {
            for (int i = 0; i < 1000; i++) {
                heap.insert((i * 7919) % 1000);
            }
            for (int i = 999; i >= 0; i--) {
                ok = ok && heap.poll() == i;
            }
            ok = ok && heap.is_empty();
        }
        check(ok, "a thousand in and out, three times over");
    }

    // ------------------------------------------------- no loitering --------
    // A removed element must not stay alive in the array.
    {
        auto p = std::make_shared<int>(5);
        BinaryHeap<std::shared_ptr<int>> heap;
        heap.insert(p);
        {
            auto back = heap.poll();
            check(back == p, "the element comes back");
        }
        check(p.use_count() == 1, "the heap no longer holds a removed element");
    }

    // ------------------------------------------------- heapsort sorts ------
    {
        bool ok = true;
        for (int len = 0; len <= 300; len++) {
            for (int kind = 0; kind < 5; kind++) {
                std::vector<int> v = make(len, kind, rng);
                std::vector<int> want = v;
                std::sort(want.begin(), want.end());
                HeapSort::heap_sort(v.data(), len);
                ok = ok && v == want;
            }
        }
        check(ok, "heapsort: every length to 300, five shapes");

        std::vector<std::string> s = {"pear", "fig", "apple", "kiwi", "date"};
        HeapSort::heap_sort(s.data(), (int) s.size());
        check(std::is_sorted(s.begin(), s.end()), "heapsort: strings");

        int big = 1000000;
        std::vector<int> v(big);
        for (int& x : v) {
            x = (int) rng();
        }
        std::vector<int> want = v;
        std::sort(want.begin(), want.end());
        HeapSort::heap_sort(v.data(), big);
        check(v == want, "heapsort: a million random ints");
    }

    // --------------------------------- the worked examples of the chapter --
    {
        int arr[] = {5, 1, 23, 8, 17, 4, 2, 6};
        int len = 8;
        for (int k = len / 2; k >= 1; k--) {
            HeapSort::sink(arr, k, len);
        }
        check((std::vector<int>(arr, arr + 8) ==
               std::vector<int>{23, 17, 5, 8, 1, 4, 2, 6}),
              "bottom-up build of the demo array");
        HeapSort::swap(arr, 1, 8);
        HeapSort::sink(arr, 1, 7);
        check((std::vector<int>(arr, arr + 8) ==
               std::vector<int>{17, 8, 5, 6, 1, 4, 2, 23}),
              "first step of the sortdown");

        // Sorting with a priority queue: insert everything, poll everything.
        int pqs[] = {5, 1, 23, 8, 17, 4, 2, 6};
        BinaryHeap<int> heap;
        for (int x : pqs) {
            heap.insert(x);
        }
        for (int i = 7; i >= 0; i--) {
            pqs[i] = heap.poll();
        }
        check((std::vector<int>(pqs, pqs + 8) ==
               std::vector<int>{1, 2, 4, 5, 6, 8, 17, 23}),
              "sorting with a BinaryHeap");
    }

    // ------------------------------- what building a heap costs, exactly --
    // Bottom-up: fewer than 2N compares and fewer than N exchanges on every
    // input, and in fact at most twice and once the sum of the heights.
    {
        bool ok = true;
        long long worst_ratio_num = 0, worst_ratio_den = 1;
        for (int n = 1; n <= 3000; n++) {
            for (int kind = 0; kind < 5; kind++) {
                std::vector<int> raw = make(n, kind, rng);
                std::vector<Counted> v;
                for (int x : raw) {
                    v.emplace_back(x);
                }
                Counted::compares = Counted::copies = 0;
                for (int k = n / 2; k >= 1; k--) {
                    HeapSort::sink(v.data(), k, n);
                }
                long long bound = n - popcount(n);
                ok = ok && Counted::compares <= 2 * bound;
                ok = ok && Counted::copies <= bound;
                ok = ok && Counted::compares < 2LL * n && Counted::copies < n;
                if (Counted::compares * worst_ratio_den >
                    worst_ratio_num * n) {
                    worst_ratio_num = Counted::compares;
                    worst_ratio_den = n;
                }
            }
        }
        check(ok, "bottom-up build: < 2N compares, < N exchanges, all inputs");
        std::cout << "  bottom-up build, N up to 3000: at most "
                  << (double) worst_ratio_num / worst_ratio_den
                  << " compares per element\n";
    }

    // Building by insertion on increasing input: every new element swims to
    // the root, so element k costs exactly floor(lg k) compares.
    {
        bool ok = true;
        for (int n : {1, 2, 10, 100, 1000, 4096, 10000}) {
            BinaryHeap<Counted> heap;
            Counted::compares = 0;
            long long want = 0;
            for (int k = 1; k <= n; k++) {
                heap.insert(Counted(k));
                want += floor_lg(k);
            }
            ok = ok && Counted::compares == want;
        }
        check(ok, "insertion build on increasing input: sum of floor(lg k)");
    }

    // ------------------------------- what one operation costs, at most -----
    // swim makes at most floor(lg N) compares, sink at most 2 floor(lg N).
    {
        bool ok = true;
        BinaryHeap<Counted> heap;
        for (int k = 1; k <= 20000; k++) {
            Counted::compares = 0;
            heap.insert(Counted((int) (rng() % 100000)));
            ok = ok && Counted::compares <= floor_lg(k);
        }
        for (int n = 20000; n >= 1; n--) {
            Counted::compares = 0;
            heap.poll();
            int left = n - 1;
            ok = ok && Counted::compares <= 2 * (left > 0 ? floor_lg(left) : 0);
        }
        check(ok, "insert <= floor(lg N), poll <= 2 floor(lg N) compares");
    }

    // ------------------------------------------------ heapsort's bound -----
    // Fewer than 2N lg N + 2N compares, on every shape.
    {
        bool ok = true;
        for (int n : {10, 100, 1000, 10000, 100000}) {
            for (int kind = 0; kind < 5; kind++) {
                std::vector<int> raw = make(n, kind, rng);
                std::vector<Counted> v;
                for (int x : raw) {
                    v.emplace_back(x);
                }
                Counted::compares = 0;
                HeapSort::heap_sort(v.data(), n);
                double lg = std::log2((double) n);
                ok = ok && Counted::compares < 2 * n * lg + 2 * n;
            }
        }
        check(ok, "heapsort makes fewer than 2N lg N + 2N compares");
    }

    // --------------------------------------------- heapsort is not stable --
    // Two equal keys are enough: the sortdown swaps them.
    {
        struct Item {
            int key;
            char tag;
            bool operator<(const Item& o) const { return key < o.key; }
        };
        Item two[] = {{1, 'a'}, {1, 'b'}};
        HeapSort::heap_sort(two, 2);
        check(two[0].tag == 'b' && two[1].tag == 'a',
              "heapsort reverses two equal keys");
    }

    std::cout << "\n";
    if (failures == 0) {
        std::cout << "Chapter 12 verification suite: all " << checks
                  << " checks pass\n";
    } else {
        std::cout << failures << " of " << checks << " checks failed\n";
    }
    return failures == 0 ? 0 : 1;
}
