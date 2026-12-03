#pragma once
#include "CompareFunctions.h"

template <typename T>
class TBinarySearch {

    public:
    static int Search(T* arr[], int const arrSize, T* key, const FCompareFunction<T>& comp);

private:
static int BinarySearchRecursiv (T* arr[], int aLow, int aHigh, T* key, const FCompareFunction<T>& comp);
};
template <typename T>
int TBinarySearch<T>::Search(T* arr[], int arraySize, T* key, const FCompareFunction<T>& comp)
{
    int aLow = 0, aHigh = arraySize - 1;
    return BinarySearchRecursiv(arr, aLow, aHigh, key, comp);
}
template <typename T>
int TBinarySearch<T>::BinarySearchRecursiv (T* arr[], int aLow, int aHigh, T* key, const FCompareFunction<T>& comp)
{
    if (aLow > aHigh) {
        return -1;
    }
    int aMid = aLow + (aHigh - aLow) / 2;

    //Check if the middle value is before or after the key.
    if (comp(arr[aMid], key)) {
        //Repeats the process in the half it is located in.
        return BinarySearchRecursiv (arr, aMid+1, aHigh, key, comp);
    }

    if (comp(key, arr[aMid])) {
        return BinarySearchRecursiv (arr, aLow, aMid-1, key, comp);
    }

    //It isn't before or after therefore they are equal
    return aMid;
}
