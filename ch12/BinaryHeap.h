#ifndef CH12_BINARY_HEAP_H
#define CH12_BINARY_HEAP_H

#include <initializer_list>

// A priority queue on a binary heap. The heap lives in a
// resizing array from index 1, so that the parent of
// position k is k / 2 and its children are 2k and 2k + 1.
// The same class is a max-heap or a min-heap, depending on
// the flag passed to the constructor.
template <typename Data>
class BinaryHeap {
private:
    Data* pq{};
    int length{0};
    int pq_size{2};
    bool is_max_heap{true};

    void swim(int k);
    void sink(int k);
    void resize(int capacity);
    bool less(int a, int b) const;
    void swap(int a, int b);

public:
    explicit BinaryHeap(bool is_max = true);
    BinaryHeap(std::initializer_list<Data> list,
               bool is_max = true);
    BinaryHeap(const BinaryHeap& src);
    BinaryHeap& operator=(const BinaryHeap& src);
    BinaryHeap(BinaryHeap&& src) noexcept;
    BinaryHeap& operator=(BinaryHeap&& src) noexcept;
    ~BinaryHeap();

    void insert(const Data& data);
    Data poll();
    Data peek() const;
    bool is_empty() const;
    int size() const;
};

#include "BinaryHeap.tpp"

#endif
