#ifndef CH09_QUICK_SORT_OPTIMISED_H
#define CH09_QUICK_SORT_OPTIMISED_H

#include "QuickSort.h"

// The practical improvements from the quick sort chapter: cut off
// to insertion sort on small subarrays, and choose the pivot as
// the median of the first, middle and last elements.
namespace QuickSortOptimised {
    static const int CUTOFF = 10;

    template<typename Data>
    void quick_sort(Data* arr, int len);

    template<typename Data>
    static void sort(Data* arr, int low, int high);

    template<typename Data>
    static void median_of_three(Data* arr, int low, int high);

    template<typename Data>
    static void insertion_sort(Data* arr, int low, int high);
}

#include "QuickSortOptimised.tpp"

#endif //CH09_QUICK_SORT_OPTIMISED_H
