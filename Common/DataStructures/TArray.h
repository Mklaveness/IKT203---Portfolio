#pragma once
#include <iostream>

template <typename T>
class TArray {
    T** data;
    int arrayIdx = 0;
    int capacity;
    bool ownsData;

    public:
    TArray(int cap, bool ownsData);
    ~TArray();

    //Gives direct access to the pointer array.
    //The caller must not delete or relocate.
    T** GetArray() {return data;}

    void Add(T* newData);
    T* GetObject(int idx);
    int GetSize() const { return arrayIdx;}
    void Swap(int idx1, int idx2);
    void SetCapacity(int newCapacity);

    void Print();

    void Sort();

    //Prevent coping the array, which can lead to accidentally sharing the pointers.
    TArray(const TArray& a) = delete;
    TArray<T>& operator=(const TArray<T>& a) = delete;
};
template <typename T>
TArray<T>::TArray(int cap, bool ownsData) :ownsData(ownsData)
{
    //The capacity needs to be at least one otherwise the add function will crash
    if (cap <= 0) {
        capacity = 1;
    }
    else {
        capacity = cap;
    }
    //Makes a new dynamic sized array
    data = new T*[capacity];
}

template <typename T>
TArray<T>::~TArray()
{
    if (ownsData) {
        for (int i = 0; i < arrayIdx; i++) {
            delete data[i];
        }
    }
    delete [] data;
}

template <typename T>
void TArray<T>::Add(T* newData)
{
    //If the array is full, then doubles the capacity by coping the pointers over to new array and deleting the old.
    if (arrayIdx == capacity) {
        SetCapacity(capacity * 2);
    }
    data[arrayIdx] = newData;
    arrayIdx++;
}
template <typename T>
T* TArray<T>::GetObject(int idx)
{
    if (idx < 0 || idx >= arrayIdx) {
        return nullptr;
    }
    return data[idx];
}

template <typename T>
void TArray<T>::Swap(int idx1, int idx2)
{
    //Checks for invalid indexes or if they are the same
    if (idx1 < 0 || idx1 >= arrayIdx || idx2 < 0 || idx2 >= arrayIdx || idx1 == idx2) {
        return;
    }
    T* temp = data[idx1];
    data[idx1] = data[idx2];
    data[idx2] = temp;
}
template <typename T>
void TArray<T>::SetCapacity(int newCapacity)
{
    if (newCapacity <= capacity) {
        return;
    }
    T** newArray = new T*[newCapacity];
    for (int i = 0; i < arrayIdx; i++) {
        newArray[i] = data[i];
    }

    delete [] data;

    data = newArray;
    capacity = newCapacity;
}

template <typename T>
void TArray<T>::Print()
{
    for (int i = 0; i < arrayIdx; i++) {
        std::cout<<"---------------------"<<std::endl;
        std::cout<<"First name: "<<data[i]->getFirstName()<<std::endl<<"Last name: "<<data[i]->getLastName()<<std::endl;
        std::cout<<"Department: "<<data[i]->departmentToString(data[i]->getDepartment())<<std::endl;
        std::cout<<"---------------------"<<std::endl;

    }
}
