//
// Created by mikae on 15.11.2026.
//

#pragma once
#include<iostream>
#include"TNode.hpp"

template<typename T>
class TQueue {
private:
    TNode<T>* head;
    TNode<T>* tail;

public:
    TQueue() : head(new TNode<T>(nullptr)), tail(head) {}
    ~TQueue() {
        while (head != nullptr) {
            TNode<T>* next = head->next;
            delete head;
            head = next;
        }
    }

    void Enqueue(T* item);
    T* Dequeue();
    T* Peek();
    bool IsEmpty() const;

    friend class TNode<T>;
};

template<typename T>
void TQueue<T>::Enqueue(T* item) {
    auto* newNode = new TNode<T>(item);
    tail->next = newNode;
    tail = newNode;
}

template<typename T>
T* TQueue<T>::Dequeue() {
    if (IsEmpty()) {
        std::cout << "could not remove from list: list empty" << std::endl;
        return nullptr;
    }
    TNode<T>* cur = head->next;
    head->next = cur->next;
    if (cur == tail) {
        tail = head;
    }
    T* data = cur->data;
    delete cur;
    return data;
}

template<typename T>
T* TQueue<T>::Peek() {
    if (IsEmpty()) {
        return nullptr;
    }
    else {
        return head->next->data;
    }
}

template<typename T>
bool TQueue<T>::IsEmpty() const{
    if (head->next == nullptr) {
        return true;
    }
    return false;
}
