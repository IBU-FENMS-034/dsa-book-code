#pragma once

template<typename Data>
void HeapSort::heap_sort(Data *arr, int len) {
    // Build the heap from the bottom up. Every position past
    // len / 2 is a leaf, and a leaf is already a heap.
    for (int k = len / 2; k >= 1; k--) {
        sink(arr, k, len);
    }

    // Sortdown: move the largest to the end, shrink the heap
    // by one, and repair the root.
    int last = len;
    while (last > 1) {
        swap(arr, 1, last--);
        sink(arr, 1, last);
    }
}

template<typename Data>
void HeapSort::sink(Data *arr, int k, int len) {
    while (2 * k <= len) {
        int j = 2 * k;
        if (j < len && less(arr, j, j + 1)) {
            j++;
        }
        if (!less(arr, k, j)) {
            break;
        }
        swap(arr, k, j);
        k = j;
    }
}

// Heap position i is array index i - 1. These two functions
// are the only ones that know it.
template<typename Data>
bool HeapSort::less(Data *arr, int i, int j) {
    return arr[i - 1] < arr[j - 1];
}

template<typename Data>
void HeapSort::swap(Data *arr, int i, int j) {
    Data temp = arr[i - 1];
    arr[i - 1] = arr[j - 1];
    arr[j - 1] = temp;
}
