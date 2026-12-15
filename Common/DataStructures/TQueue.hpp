#pragma once
#include<iostream>
#include"TNode.hpp"

template<typename T>
class TQueue {
private:
    TNode<T>* head;
    TNode<T>* tail;
    bool ownsData;

public:
    explicit TQueue(bool ownsData = false) : head(new TNode<T>(nullptr)), tail(head), ownsData(ownsData) {}
    //time O(n) loops through every node
    ~TQueue() {
        while (head != nullptr) {
            TNode<T>* next = head->next;
            if (ownsData) {
                delete head->data;
            }
            delete head;
            head = next;
        }
    }

    //time O(1) every operation, tail -> enqueue, dequeue from head, peek get head next, isempty one check
    void Enqueue(T* item);
    T* Dequeue();
    T* Peek();
    bool IsEmpty() const;


    //prevents coping the queue
    TQueue(const TQueue&) = delete;
    TQueue& operator=(const TQueue&) = delete;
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
