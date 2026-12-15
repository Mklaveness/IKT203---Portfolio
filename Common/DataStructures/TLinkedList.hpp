//
// Created by mikae on 10.11.2026.
//

#pragma once
#include <functional>

#include"TNode.hpp"

template<typename T>
class TLinkedList {
    TNode<T>* head;
    TNode<T>* tail;
    int count = 0;
    bool ownsData;

public:
    TLinkedList(bool ownsData);
    ~TLinkedList();

    void Append(T* data);
    int GetCount() const;
    TNode<T>* GetHead();
    TNode<T>* GetTail();

    //Prevents coping the list.
    TLinkedList(const TLinkedList<T>&) = delete;
    TLinkedList<T>& operator=(const TLinkedList<T>& list) = delete;
};

template<typename T>
TLinkedList<T>::TLinkedList(bool ownsData) : ownsData(ownsData) {
    head = new TNode<T>(nullptr);
    tail = new TNode<T>(nullptr);

    head->SetNext(tail);
    head->SetPrev(nullptr);

    tail->SetPrev(head);
    tail->SetNext(nullptr);
}

//time O(n) loops thorugh list
template <typename T>
TLinkedList<T>::~TLinkedList() {
    TNode<T>* current = head;
    while (current != nullptr) {
        TNode<T>* next = current->GetNext();
        if (ownsData) {
            delete current->data;
        }
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}

//Time O(1) becuase of tail sentinel
template<typename T>
void TLinkedList<T>::Append(T* data) {
    TNode<T>* newNode = new TNode<T>(data);

    TNode<T>* current = tail->GetPrev();
    current->SetNext(newNode);
    tail->SetPrev(newNode);
    newNode->SetNext(tail);
    newNode->SetPrev(current);

    count++;
}

template<typename T>
int TLinkedList<T>::GetCount() const {
    return count;
}

template<typename T>
TNode<T>* TLinkedList<T>::GetHead()
{
    return head;
}
template<typename T>
TNode<T>* TLinkedList<T>::GetTail()
{
    return tail;
}