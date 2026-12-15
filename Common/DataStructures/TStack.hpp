//
// Created by mikae on 26.11.2026.
//

#pragma once
#include<iostream>
#include"TNode.hpp"


template<typename T>
class TStack {
private:
    TNode<T>* top;
    bool ownsData;


public:
    explicit TStack(bool ownsData = false) : top(nullptr), ownsData(ownsData){}
    //time O(n) loops through every node
    ~TStack() {
        while (top != nullptr) {
            TNode<T>* cur = top;
            top = cur->next;
            if (ownsData) {
                delete cur->data;
            }
            delete cur;
        }
    }

    //every operation exept printelements: O(1)
    T* Pop();
    T* Peek();
    void Push(T* item);
    bool IsEmpty();
    void PrintElements();


    //Prevents coping the stack.
    TStack(const TStack<T>&) = delete;
    TStack<T>& operator=(const TStack<T>&) = delete;
    friend class TNode<T>;
};

template<typename T>
T* TStack<T>::Pop() {
    if (IsEmpty()){std::cout << "stack emtpy could not pop"; return nullptr;}
    TNode<T>* curr = top;
    top = top->next;
    T* data = curr->data;
    delete curr;
    return data;
}

template<typename T>
T* TStack<T>::Peek() {
    if (IsEmpty()){std::cout << "stack empty could not pop"; return nullptr;}

    return top->data;
}

template<typename T>
void TStack<T>::Push(T* item) {
    if (item == nullptr){return;}
    auto* newNode = new TNode(item);
    newNode->next = top;
    top = newNode;
}

template<typename T>
bool TStack<T>::IsEmpty() {
    if (top == nullptr) {
        return true;
    }
    return false;
}

//time O(n) loops through elements
template<typename T>
void TStack<T>::PrintElements() {
    if (IsEmpty()){std::cout << "no elements to show: list is empty"; return;}
    TNode<T>* cur = top;
    while (cur != nullptr) {
        std::cout << *(cur->data);
        cur = cur->next;
    }
}