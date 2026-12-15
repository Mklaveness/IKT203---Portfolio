#pragma once
#include "../MiscUtils/CompareFunctions.hpp"

template <typename T>
class TMinHeap {
private:
    void SiftUp(int aIndex);
    void SiftDown(int aIndex);
    void Swap(int aFirst, int aSecond);
    void Grow();

    static int Parent(int aIndex) { return (aIndex - 1) / 2; }
    static int LeftChild(int aIndex) { return 2 * aIndex + 1; }
    static int RightChild(int aIndex) { return 2 * aIndex + 2; }

    T** data;
    int size;
    int capacity;
    bool ownsData;
    FCompareFunction<T> compare;

public:
    TMinHeap(const FCompareFunction<T>& aCompare, bool aOwnsData, int aCapacity = 16);
    ~TMinHeap();

    TMinHeap(const TMinHeap&) = delete;
    TMinHeap& operator=(const TMinHeap&) = delete;

    void Push(T* aItem);
    T* Pop();
    T* Peek() const;
    bool IsEmpty() const;
    int GetSize() const;
};

template <typename T>
TMinHeap<T>::TMinHeap(const FCompareFunction<T>& aCompare, bool aOwnsData, int aCapacity)
    : data(nullptr), size(0), capacity(aCapacity > 0 ? aCapacity : 1), ownsData(aOwnsData), compare(aCompare) {
    data = new T*[capacity];
}

template <typename T>
TMinHeap<T>::~TMinHeap() {
    if (ownsData) {
        for (int i = 0; i < size; i++) {
            delete data[i];
        }
    }
    delete[] data;
}

//Complexity: Time O(log n), Space O(1)
template <typename T>
void TMinHeap<T>::Push(T* aItem) {
    if (aItem == nullptr) {
        return;
    }
    if (size == capacity) {
        Grow();
    }
    data[size] = aItem;
    size++;
    SiftUp(size - 1);
}

//Complexity: Time O(log n), Space O(1)
template <typename T>
T* TMinHeap<T>::Pop() {
    if (IsEmpty()) {
        return nullptr;
    }
    T* top = data[0];
    size--;
    if (size > 0) {
        data[0] = data[size];
        SiftDown(0);
    }
    return top;
}

template <typename T>
T* TMinHeap<T>::Peek() const {
    if (IsEmpty()) {
        return nullptr;
    }
    return data[0];
}

template <typename T>
bool TMinHeap<T>::IsEmpty() const {
    return size == 0;
}

template <typename T>
int TMinHeap<T>::GetSize() const {
    return size;
}

//Complexity: Time O(log n), Space O(1)
template <typename T>
void TMinHeap<T>::SiftUp(int aIndex) {
    while (aIndex > 0 && compare(data[aIndex], data[Parent(aIndex)])) {
        Swap(aIndex, Parent(aIndex));
        aIndex = Parent(aIndex);
    }
}

//Complexity: Time O(log n), Space O(1)
template <typename T>
void TMinHeap<T>::SiftDown(int aIndex) {
    while (true) {
        int smallest = aIndex;
        int left = LeftChild(aIndex);
        int right = RightChild(aIndex);

        if (left < size && compare(data[left], data[smallest])) {
            smallest = left;
        }
        if (right < size && compare(data[right], data[smallest])) {
            smallest = right;
        }
        if (smallest == aIndex) {
            return;
        }
        Swap(aIndex, smallest);
        aIndex = smallest;
    }
}

template <typename T>
void TMinHeap<T>::Swap(int aFirst, int aSecond) {
    T* temp = data[aFirst];
    data[aFirst] = data[aSecond];
    data[aSecond] = temp;
}

//Complexity: Time O(n),  Space O(n)
template <typename T>
void TMinHeap<T>::Grow() {
    int newCapacity = capacity * 2;
    T** newData = new T*[newCapacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}
