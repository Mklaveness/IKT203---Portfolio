//
// Created by mikae on 10.11.2026.
//

#pragma once
template<typename T>
class TLinkedList;


template<typename T>
class TMergeSort;

//nodes for a doubly linked list
//generalized with template
template<typename T>
class TNode {
    //pointer to data / class
    T* data;
    //pinter to next node
    TNode<T>* next;
    //pointer to previous node
    TNode<T>* previous;

    //setters
    void SetNext(TNode<T>* node);
    void SetPrev(TNode<T>* node);
    void SetData(T* d);

public:
    TNode(T* d);

    T* GetData();
    TNode<T>* GetNext();
    TNode<T>* GetPrev();

    friend class TLinkedList<T>;
    friend class TMergeSort<T>;
};

template<typename T>
TNode<T>::TNode(T* d) : data(d), next(nullptr), previous(nullptr){}

template<typename T>
T* TNode<T>::GetData() {
    return data;
}
template<typename T>
TNode<T>* TNode<T>::GetNext() {
    return next;
}
template<typename T>
TNode<T>* TNode<T>::GetPrev() {
    return previous;
}

template<typename T>
void TNode<T>::SetNext(TNode<T>* node) {
    next = node;
}
template<typename T>
void TNode<T>::SetPrev(TNode<T>* node) {
    previous = node;
}

template<typename T>
void TNode<T>::SetData(T* d) {
    data = d;
}
