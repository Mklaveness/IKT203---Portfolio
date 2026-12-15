#pragma once
#include "CompareFunctions.hpp"

//Linear search big O notation
//Time complexity is O(n).
//Space complexity is O(1).
//Does not require sorted data
template<typename T>
class TLinearSearch {
public:
    static int Search(T* arr[], T* key, int arrSize, const FCompareFunction<T>& comp);
};

template<typename T>
int TLinearSearch<T>::Search(T *arr[], T* key, int arrSize, const FCompareFunction<T> &comp)
{
    for (int i = 0; i < arrSize; i++) {
        //If the key is not in front or behind it is the same
        if (!comp(arr[i], key) && !comp(key, arr[i])) {
            return i;
        }
    }
    return -1;
}
