#ifndef CH09_QUICK_SORT_H
#define CH09_QUICK_SORT_H

// Quicksort with Sedgewick's two-way partition, and the shuffle that turns its
// worst case from a property of the caller's data into a matter of luck.
namespace QuickSort {
    template<typename Data>
    void quick_sort(Data* arr, int len);

    template<typename Data>
    static void shuffle(Data* arr, int len);

    // Sort arr[low..high], inclusive at both ends.
    template<typename Data>
    static void sort(Data* arr, int low, int high);

    // Rearrange arr[low..high] around arr[low] and return where the
    // pivot ended up, with nothing larger to its left and nothing
    // smaller to its right.
    template<typename Data>
    static int partition(Data* arr, int low, int high);

    template<typename Data>
    static void swap(Data* arr, int i, int j);
}

#include "QuickSort.tpp"

#endif
