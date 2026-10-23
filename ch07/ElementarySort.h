#ifndef CH07_ELEMENTARY_SORT_H
#define CH07_ELEMENTARY_SORT_H

// The four elementary sorts. bubble_sort is the course's
// Sort::bubble_sort from Week 4, the other three are from
// Week 5.
namespace ElementarySort {
    template<typename Data>
    static void swap(Data* arr, int a, int b);
    template<typename Data>
    void bubble_sort(Data* arr, int len);
    template<typename Data>
    void selection_sort(Data* arr, int len);
    template<typename Data>
    void insertion_sort(Data* arr, int len);
    template<typename Data>
    void shell_sort(Data* arr, int len);
}

#include "ElementarySort.tpp"

#endif //CH07_ELEMENTARY_SORT_H
