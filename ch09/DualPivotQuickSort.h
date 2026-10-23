#ifndef CH09_DUAL_PIVOT_QUICK_SORT_H
#define CH09_DUAL_PIVOT_QUICK_SORT_H

#include "QuickSort.h"

// Quicksort with two pivots and three parts, which is Yaroslavskiy's scheme
// and the algorithm Java uses on arrays of primitives.
namespace DualPivotQuickSort {
    template<typename Data>
    void quick_sort(Data* arr, int len);

    template<typename Data>
    static void shuffle(Data* arr, int len);

    template<typename Data>
    static void sort(Data* arr, int low, int high);

    // Rearrange arr[low..high] around two pivots and return where they
    // ended up, smaller first, in a new array of two the caller deletes.
    template<typename Data>
    int* partition(Data* arr, int low, int high);

    template<typename Data>
    static void swap(Data* arr, int i, int j);
}

#include "DualPivotQuickSort.tpp"

#endif
