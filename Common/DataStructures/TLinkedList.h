//
// Created by mikae on 10.11.2026.
//

#ifndef MUSICPLAYER_TLINKEDLIST_H
#define MUSICPLAYER_TLINKEDLIST_H
#include"TNode.h"

template<typename T>
class TLinkedList {
private:
    TNode<T>* head;
    TNode<T>* tail;
    int count = 0;

    bool ownsData;

public:
    TLinkedList(bool ownsData);
    ~TLinkedList();

    void Append(T* data);
    T* GetObject(int idx);
    int GetCount();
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

template <typename T>
TLinkedList<T>::~TLinkedList() {
    TNode<T>* current = head;
    while (current != nullptr) {
        TNode<T>* next = current->GetNext();
        if (ownsData) {
            delete current->GetData();
        }
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}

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
T* TLinkedList<T>::GetObject(int idx) {
    int i = 0;
    for (TNode<T>* n = head; n != nullptr; n = n->GetNext()) {
        if (i == idx) {
            return n->GetData();
            break;
        }
        else {
            i++;
        }
    }
    return nullptr;
}

template<typename T>
int TLinkedList<T>::GetCount() {
    return count;
}


#endif //MUSICPLAYER_TLINKEDLIST_H
