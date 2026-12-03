#pragma once
#include <functional>
template<typename T>
using FCompareFunction = std::function<bool(const T* a, const T* b)>;


template<typename T>
class TQuickSort {
    public:

    static void Sort(T* arr[], int arrSize, const FCompareFunction<T>& comp);

private:
    static void QuickSort(T* arr[], int aLow, int aHigh, const FCompareFunction<T>& comp);
    static int Partition(T* arr[], int low, int high, const FCompareFunction<T>& comp);
    static void Swap(T* arr[], int a, int b);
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
