#ifndef CH12_HEAP_SORT_H
#define CH12_HEAP_SORT_H

// Heapsort, in place: build a max-heap inside the array,
// then move the largest element to the end, one at a time.
// The heap positions run from 1 to len, as in BinaryHeap,
// and less() and swap() turn them into array indices.
namespace HeapSort {
    template<typename Data>
    void heap_sort(Data* arr, int len);

    // Sink heap position k of the heap arr[1..len].
    template<typename Data>
    static void sink(Data* arr, int k, int len);

    template<typename Data>
    static bool less(Data* arr, int i, int j);

    template<typename Data>
    static void swap(Data* arr, int i, int j);
}

#include "HeapSort.tpp"

#endif
