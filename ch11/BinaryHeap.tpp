#pragma once
#include <stdexcept>

template<typename Data>
BinaryHeap<Data>::BinaryHeap(bool is_max) {
    pq = new Data[pq_size]{};
    is_max_heap = is_max;
}

// Copy everything in, then build the heap from the bottom up,
// which costs fewer than 2N comparisons. Inserting the elements
// one at a time would cost up to N lg N.
template<typename Data>
BinaryHeap<Data>::BinaryHeap(std::initializer_list<Data> list,
                             bool is_max) {
    is_max_heap = is_max;
    length = (int) list.size();
    pq_size = length + 1;
    pq = new Data[pq_size]{};

    int i = 1;
    for (const Data& item : list) {
        pq[i++] = item;
    }
    for (int k = length / 2; k >= 1; k--) {
        sink(k);
    }
}

template<typename Data>
BinaryHeap<Data>::BinaryHeap(const BinaryHeap &src) {
    length = src.length;
    pq_size = src.pq_size;
    is_max_heap = src.is_max_heap;
    pq = new Data[pq_size]{};

    for (int i = 1; i <= length; i++) {
        pq[i] = src.pq[i];
    }
}

template<typename Data>
BinaryHeap<Data> &BinaryHeap<Data>::operator=(const BinaryHeap &src) {
    if (this != &src) {
        delete[] pq;

        length = src.length;
        pq_size = src.pq_size;
        is_max_heap = src.is_max_heap;
        pq = new Data[pq_size]{};
        for (int i = 1; i <= length; i++) {
            pq[i] = src.pq[i];
        }
    }
    return *this;
}

// The source is left empty and without an array. insert()
// knows how to give it one, so it can still be used.
template<typename Data>
BinaryHeap<Data>::BinaryHeap(BinaryHeap &&src) noexcept {
    pq = src.pq;
    length = src.length;
    pq_size = src.pq_size;
    is_max_heap = src.is_max_heap;

    src.pq = nullptr;
    src.length = 0;
    src.pq_size = 0;
}

template<typename Data>
BinaryHeap<Data> &BinaryHeap<Data>::operator=(BinaryHeap &&src) noexcept {
    if (this != &src) {
        delete[] pq;

        pq = src.pq;
        length = src.length;
        pq_size = src.pq_size;
        is_max_heap = src.is_max_heap;

        src.pq = nullptr;
        src.length = 0;
        src.pq_size = 0;
    }
    return *this;
}

template<typename Data>
BinaryHeap<Data>::~BinaryHeap() {
    delete[] pq;
}

template<typename Data>
void BinaryHeap<Data>::insert(const Data &data) {
    // Slot 0 is never used, so the array is full when
    // length + 1 reaches its size.
    if (length + 1 >= pq_size) {
        resize(pq_size == 0 ? 2 : 2 * pq_size);
    }
    pq[++length] = data;
    swim(length);
}

template<typename Data>
void BinaryHeap<Data>::swim(int k) {
    while (k > 1 && less(k / 2, k)) {
        swap(k, k / 2);
        k = k / 2;
    }
}

template<typename Data>
Data BinaryHeap<Data>::poll() {
    if (is_empty()) {
        throw std::out_of_range("BinaryHeap is empty");
    }
    Data top = pq[1];
    swap(1, length--);
    // The old top now sits just past the end. Overwrite it,
    // so the heap does not keep it alive.
    pq[length + 1] = Data{};

    if (length > 0 && length == pq_size / 4) {
        resize(pq_size / 2);
    }

    sink(1);
    return top;
}

template<typename Data>
void BinaryHeap<Data>::sink(int k) {
    while (2 * k <= length) {
        int j = 2 * k;
        if (j < length && less(j, j + 1)) {
            ++j;
        }

        if (!less(k, j)) {
            break;
        }

        swap(k, j);
        k = j;
    }
}

template<typename Data>
Data BinaryHeap<Data>::peek() const {
    if (is_empty()) {
        throw std::out_of_range("BinaryHeap is empty");
    }
    return pq[1];
}

template<typename Data>
bool BinaryHeap<Data>::is_empty() const {
    return length == 0;
}

template<typename Data>
int BinaryHeap<Data>::size() const {
    return length;
}

template<typename Data>
void BinaryHeap<Data>::resize(int capacity) {
    Data* copy = new Data[capacity]{};
    for (int i = 1; i <= length; i++) {
        copy[i] = pq[i];
    }
    delete[] pq;
    pq = copy;
    pq_size = capacity;
}

// "Should a sit below b?" In a max-heap that means a is
// smaller; in a min-heap it means a is larger. Only < is
// used, so Data needs nothing more than that.
template<typename Data>
bool BinaryHeap<Data>::less(int a, int b) const {
    return is_max_heap ? pq[a] < pq[b] : pq[b] < pq[a];
}

template<typename Data>
void BinaryHeap<Data>::swap(int a, int b) {
    Data temp = pq[a];
    pq[a] = pq[b];
    pq[b] = temp;
}
