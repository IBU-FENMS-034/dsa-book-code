// Reproduces every measured table in Chapter 12.
//
// Times are from one machine and will differ on yours. The comparison counts
// depend only on the seeds, and will not.
//
//   c++ -std=c++17 -O2 -o experiments experiments.cpp && ./experiments
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include "BinaryHeap.h"
#include "HeapSort.h"
#include "../ch08/MergeSort.h"
#include "../ch09/QuickSort.h"

using Clock = std::chrono::steady_clock;

static std::vector<int> random_values(int len, int range, unsigned seed) {
    std::vector<int> v(len);
    std::mt19937 rng(seed);
    for (int i = 0; i < len; i++) {
        v[i] = (int) (rng() % (unsigned) range);
    }
    return v;
}

// A key that counts its comparisons. Every structure and sort here compares
// with < alone, so this sees all of them.
struct Counted {
    int v{0};
    static long long compares;
    Counted() = default;
    explicit Counted(int x) : v(x) {}
    bool operator<(const Counted& o) const {
        compares++;
        return v < o.v;
    }
};
long long Counted::compares = 0;

// The two priority queues of Chapter 4, on an array, for the race. Neither is
// printed in the book; both are as simple as they can be.
struct UnsortedPQ {
    std::vector<int> a;
    void insert(int x) { a.push_back(x); }
    int poll() {
        int best = 0;
        for (int i = 1; i < (int) a.size(); i++) {
            if (a[best] < a[i]) {
                best = i;
            }
        }
        int top = a[best];
        a[best] = a.back();
        a.pop_back();
        return top;
    }
};

struct SortedPQ {
    std::vector<int> a;                      // ascending, largest at the back
    void insert(int x) {
        a.push_back(x);
        int i = (int) a.size() - 1;
        while (i > 0 && x < a[i - 1]) {      // insertion sort's inner loop
            a[i] = a[i - 1];
            i--;
        }
        a[i] = x;
    }
    int poll() {
        int top = a.back();
        a.pop_back();
        return top;
    }
};

// N insertions followed by N removals, the fastest of a few runs.
template <typename PQ>
static double race(const std::vector<int>& v, long long& checksum) {
    double best = 1e30, spent = 0;
    for (int run = 0; run < 20 && spent < 1.0; run++) {
        PQ pq;
        auto start = Clock::now();
        for (int x : v) {
            pq.insert(x);
        }
        long long sum = 0;
        for (size_t i = 0; i < v.size(); i++) {
            sum += pq.poll();
        }
        auto stop = Clock::now();
        double t = std::chrono::duration<double>(stop - start).count();
        best = std::min(best, t);
        spent += t;
        checksum += sum;
    }
    return best;
}

struct HeapPQ {
    BinaryHeap<int> h;
    void insert(int x) { h.insert(x); }
    int poll() { return h.poll(); }
};

// The fastest of as many runs as fit in a second and a half, which is what
// Chapter 7 settled on: everything that varies between runs adds time.
template <typename Fn>
static double time_it(const std::vector<int>& v, Fn run, long long& checksum) {
    double best = 1e30, spent = 0;
    for (int i = 0; i < 40 && spent < 1.5; i++) {
        std::vector<int> a = v;
        auto start = Clock::now();
        run(a);
        auto stop = Clock::now();
        double t = std::chrono::duration<double>(stop - start).count();
        best = std::min(best, t);
        spent += t;
        for (size_t k = 0; k < a.size(); k += 997) {
            checksum += a[k];
        }
    }
    return best;
}

static std::vector<Counted> counted(const std::vector<int>& v) {
    std::vector<Counted> out;
    out.reserve(v.size());
    for (int x : v) {
        out.emplace_back(x);
    }
    return out;
}

int main() {
    long long checksum = 0;
    std::srand(31337);

    // ---------------------------------------------------------- TABLE 1 ----
    // Three priority queues on the same workload: N random insertions, then N
    // removals of the largest.
    std::cout << "TABLE 1  Seconds for N inserts then N removals\n";
    std::cout << std::setw(10) << "N" << std::setw(12) << "unsorted"
              << std::setw(12) << "sorted" << std::setw(12) << "heap" << "\n";
    for (int n = 1000; n <= 64000; n *= 2) {
        std::vector<int> v = random_values(n, 1000000, 4096u + n);
        std::cout << std::setw(10) << n << std::fixed << std::setprecision(5)
                  << std::setw(12) << race<UnsortedPQ>(v, checksum)
                  << std::setw(12) << race<SortedPQ>(v, checksum)
                  << std::setw(12) << race<HeapPQ>(v, checksum) << "\n";
    }

    // ---------------------------------------------------------- TABLE 2 ----
    // What one operation costs on average in a heap of about N random keys,
    // against the worst-case bounds. Insertions are averaged over the second
    // half of building the heap, removals over the first N / 10 removals, so
    // that the heap stays close to N keys throughout. (Alternating removals
    // and insertions instead would let the heap fill up with small keys, since
    // every removal takes the largest.)
    std::cout << "\nTABLE 2  Average compares per operation on a heap of N"
              << " random keys\n";
    std::cout << std::setw(10) << "N" << std::setw(10) << "height"
              << std::setw(12) << "insert" << std::setw(12) << "poll"
              << std::setw(12) << "2 x height" << "\n";
    for (int n = 1000; n <= 1000000; n *= 10) {
        std::mt19937 rng(77u + n);
        BinaryHeap<Counted> heap;
        long long ins = 0, pol = 0;
        for (int i = 1; i <= n; i++) {
            Counted::compares = 0;
            heap.insert(Counted((int) (rng() % (1u << 30))));
            if (i > n / 2) {
                ins += Counted::compares;
            }
        }
        int removals = n / 10;
        Counted::compares = 0;
        for (int r = 0; r < removals; r++) {
            heap.poll();
        }
        pol = Counted::compares;
        int height = (int) std::floor(std::log2((double) n));
        std::cout << std::setw(10) << n << std::setw(10) << height
                  << std::fixed << std::setprecision(2)
                  << std::setw(12) << (double) ins / (n - n / 2)
                  << std::setw(12) << (double) pol / removals
                  << std::setw(12) << 2 * height << "\n";
    }

    // ---------------------------------------------------------- TABLE 3 ----
    // Two ways to build a heap of N keys, in compares per key: N insertions,
    // and the bottom-up construction. Increasing input is the worst case for
    // insertions, since every new key swims all the way to the root.
    std::cout << "\nTABLE 3  Compares per key to build a heap\n";
    std::cout << std::setw(10) << "N" << std::setw(14) << "insert rand"
              << std::setw(14) << "insert incr" << std::setw(14) << "bottom rand"
              << std::setw(14) << "bottom incr" << "\n";
    for (int n = 1000; n <= 1000000; n *= 10) {
        std::vector<int> rnd = random_values(n, 1 << 30, 99u + n);
        std::vector<int> inc(n);
        for (int i = 0; i < n; i++) {
            inc[i] = i;
        }
        std::cout << std::setw(10) << n << std::fixed << std::setprecision(3);
        for (const std::vector<int>* src : {&rnd, &inc}) {
            BinaryHeap<Counted> heap;
            Counted::compares = 0;
            for (int x : *src) {
                heap.insert(Counted(x));
            }
            std::cout << std::setw(14) << (double) Counted::compares / n;
        }
        for (const std::vector<int>* src : {&rnd, &inc}) {
            std::vector<Counted> a = counted(*src);
            Counted::compares = 0;
            for (int k = n / 2; k >= 1; k--) {
                HeapSort::sink(a.data(), k, n);
            }
            std::cout << std::setw(14) << (double) Counted::compares / n;
        }
        std::cout << "\n";
    }

    // ---------------------------------------------------------- TABLE 4 ----
    // The same arrays as Chapter 10's Table 10.5: values from 0 to a million.
    std::cout << "\nTABLE 4  Seconds to sort N values drawn from 0 to "
              << "1,000,000\n";
    std::cout << std::setw(10) << "N";
    for (const char* n : {"heap", "merge", "quick", "std::sort",
                          "sort_heap"}) {
        std::cout << std::setw(12) << n;
    }
    std::cout << "\n";
    for (int n = 100000; n <= 3200000; n *= 2) {
        std::vector<int> v = random_values(n, 1000000, 90210u);
        std::cout << std::setw(10) << n << std::fixed << std::setprecision(4);
        std::cout << std::setw(12) << time_it(v, [](std::vector<int>& a) {
            HeapSort::heap_sort(a.data(), (int) a.size()); }, checksum);
        std::cout << std::setw(12) << time_it(v, [](std::vector<int>& a) {
            MergeSort::merge_sort(a.data(), (int) a.size()); }, checksum);
        std::cout << std::setw(12) << time_it(v, [](std::vector<int>& a) {
            QuickSort::quick_sort(a.data(), (int) a.size()); }, checksum);
        std::cout << std::setw(12) << time_it(v, [](std::vector<int>& a) {
            std::sort(a.begin(), a.end()); }, checksum);
        std::cout << std::setw(12) << time_it(v, [](std::vector<int>& a) {
            std::make_heap(a.begin(), a.end());
            std::sort_heap(a.begin(), a.end()); }, checksum);
        std::cout << "\n";
    }

    // ---------------------------------------------------------- TABLE 5 ----
    // Compares, divided by N lg N, for a million keys in four arrangements.
    // Heapsort barely notices the order; the other two are for comparison.
    std::cout << "\nTABLE 5  Compares / (N lg N), N = 1,000,000\n";
    {
        int n = 1000000;
        double nlgn = n * std::log2((double) n);
        std::vector<int> rnd = random_values(n, 1 << 30, 1234u);
        std::vector<int> inc(n), dec(n), same(n, 42);
        for (int i = 0; i < n; i++) {
            inc[i] = i;
            dec[i] = n - i;
        }
        const char* names[] = {"random", "increasing", "decreasing",
                               "all equal"};
        const std::vector<int>* inputs[] = {&rnd, &inc, &dec, &same};
        std::cout << std::setw(12) << "input" << std::setw(12) << "heap"
                  << std::setw(12) << "merge" << std::setw(12) << "quick"
                  << "\n";
        for (int s = 0; s < 4; s++) {
            std::cout << std::setw(12) << names[s] << std::fixed
                      << std::setprecision(3);
            std::vector<Counted> a = counted(*inputs[s]);
            Counted::compares = 0;
            HeapSort::heap_sort(a.data(), n);
            std::cout << std::setw(12) << Counted::compares / nlgn;
            a = counted(*inputs[s]);
            Counted::compares = 0;
            MergeSort::merge_sort(a.data(), n);
            std::cout << std::setw(12) << Counted::compares / nlgn;
            a = counted(*inputs[s]);
            Counted::compares = 0;
            QuickSort::quick_sort(a.data(), n);
            std::cout << std::setw(12) << Counted::compares / nlgn << "\n";
        }
    }

    std::cout << "\n(checksum " << checksum << ")\n";
    return 0;
}
