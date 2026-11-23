#pragma once
#include "QuickSort.h"

template<typename Data>
void QuickSortOptimised::quick_sort(Data *arr, int len) {
    QuickSort::shuffle(arr, len);
    sort(arr, 0, len - 1);
}

template<typename Data>
void QuickSortOptimised::sort(Data *arr, int low, int high) {
    if (high <= low + CUTOFF - 1) {
        insertion_sort(arr, low, high);
        return;
    }

    median_of_three(arr, low, high);
    int j = QuickSort::partition(arr, low, high);
    sort(arr, low, j - 1);
    sort(arr, j + 1, high);
}

template<typename Data>
void QuickSortOptimised::median_of_three(Data *arr, int low,
                                         int high) {
    int mid = low + (high - low) / 2;
    if (arr[mid] < arr[low]) {
        QuickSort::swap(arr, low, mid);
    }
    if (arr[high] < arr[low]) {
        QuickSort::swap(arr, low, high);
    }
    if (arr[high] < arr[mid]) {
        QuickSort::swap(arr, mid, high);
    }

    // Now arr[low] <= arr[mid] <= arr[high], and the
    // partition takes its pivot from arr[low], so the
    // median goes there.
    QuickSort::swap(arr, low, mid);
}

template<typename Data>
void QuickSortOptimised::insertion_sort(Data *arr, int low,
                                        int high) {
    for (int i = low + 1; i <= high; i++) {
        Data key = arr[i];
        int j = i - 1;
        while (j >= low && key < arr[j]) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
