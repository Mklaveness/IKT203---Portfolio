#pragma once
#include "CompareFunctions.hpp"

//QuickSort big O notation
//Time complexity is on average O(n log(n)), worst case is O(n^2).
//Middle pivot avoids the worst case when the array is already sorted.
//Space complexity is on average O(log(n)), worst case is O(n).
//Not stable.
template<typename T>
class TQuickSort {
    static void QuickSort(T* arr[], int aLow, int aHigh, const FCompareFunction<T>& comp);
    static int Partition(T* arr[], int aLow, int aHigh, const FCompareFunction<T>& comp);
    static void Swap(T* arr[], int a, int b);

    public:

    static void Sort(T* arr[], int arrSize, const FCompareFunction<T>& comp);
};

template <typename T>
void TQuickSort<T>::Sort(T* arr[], int const arrSize, const FCompareFunction<T>& comp)
{
    QuickSort(arr, 0, arrSize - 1, comp);
}
template <typename T>
void TQuickSort<T>::QuickSort(T* arr[], int aLow, int aHigh, const FCompareFunction<T>& comp)
{
    if (aLow >= aHigh) {
        return;
    }
    int pivotIdx = Partition(arr, aLow, aHigh, comp);

    QuickSort(arr, aLow, pivotIdx - 1, comp);
    QuickSort(arr, pivotIdx + 1, aHigh, comp);

}


template<typename T>
void TQuickSort<T>::Swap(T* arr[], int a, int b)
{
    T* temp = arr[a];
    arr[a] = arr[b];
    arr[b] = temp;
}

template<typename T>
int TQuickSort<T>::Partition(T* arr[], int aLow, int aHigh, const FCompareFunction<T>& comp)
{
    //Sets pivot to the middle value to reduse sorting time, when the list is already sorted.
    int aMid = aLow + (aHigh - aLow) / 2;
    Swap(arr, aMid, aHigh);

    T* pivot = arr[aHigh];
    int pivotIdx = aLow;

    for ( int j = aLow; j < aHigh ; j++ )
    {
        // Checks if arr[j] comes before the pivot
        if (comp(arr[j], pivot)) {
            Swap(arr, pivotIdx, j);
            pivotIdx++;
        }
    }
    Swap(arr, pivotIdx, aHigh);
    return pivotIdx;
}