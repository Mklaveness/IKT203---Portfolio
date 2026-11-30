//
// Created by mikae on 10.11.2026.
//

#pragma once
#include <functional>

#include"TNode.hpp"

template<typename T>
class TLinkedList {

public:
    TLinkedList(bool ownsData);
    ~TLinkedList();

    void Append(T* data);
    T* GetObject(int idx);
    int GetCount();

    using FCompare = std::function<bool(const T* a, const T* b)>;

     void mergeSort(FCompare comp);


private:
    TNode<T>* head;
    TNode<T>* tail;
    int count = 0;
    bool ownsData;

    TNode<T>* mergeSortRecursive(TNode<T>* startNode, FCompare& comp,int length);
    TNode<T>* merge(TNode<T>* leftNode, TNode<T>* rightNode, FCompare& comp);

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

//Merge Sort
template<typename T>
void TLinkedList<T>::mergeSort(FCompare comp)
{
    if (count <= 0) return;

    //Cuts off the tail temporary
    TNode<T>* lastNode = tail->GetPrev();
    lastNode->SetNext(nullptr);

    //Sets the dummy node to the first node after it has been sorted
    head->SetNext(mergeSortRecursive(head->GetNext(), comp, count));

    //Sets prev pointers
    TNode<T>* curr = head;
    while (curr->GetNext() != nullptr) {
        TNode<T>* temp = curr->GetNext();
        temp->SetPrev(curr);
        curr = temp;
    }

    //Connects the tail again
    curr->SetNext(tail);
    tail->SetPrev(curr);
}
template<typename T>
TNode<T>* TLinkedList<T>::merge(TNode<T>* leftNode, TNode<T>* rightNode, FCompare& comp)
{
    //Checks if any nodes are empty
    if (leftNode == nullptr) { return rightNode; }
    if (rightNode == nullptr) { return leftNode; }


    //Sets the new startNode to either the left node or the right node
    TNode<T>* newStartNode;
    if (comp(rightNode->GetData(), leftNode->GetData())) {
        newStartNode = rightNode;
        rightNode = rightNode->GetNext();
    } else {
        newStartNode = leftNode;
        leftNode = leftNode->GetNext();
    }

    //Tail always follows the last node in the "new" list
    TNode<T>* tailNode = newStartNode;
    while (leftNode != nullptr && rightNode != nullptr) {
        if (comp(rightNode->GetData(), leftNode->GetData())) {
            tailNode->SetNext(rightNode);
            rightNode = rightNode->GetNext();
        }
        else {
            tailNode->SetNext(leftNode);
            leftNode = leftNode->GetNext();
        }
        tailNode = tailNode->GetNext();
    }
    while (leftNode != nullptr || rightNode != nullptr) {
        if (leftNode != nullptr) {
            tailNode->SetNext(leftNode);
            leftNode = leftNode->GetNext();
            tailNode = tailNode->GetNext();
        } else {
            tailNode->SetNext(rightNode);
            rightNode = rightNode->GetNext();
            tailNode = tailNode->GetNext();
        }
    }
    return newStartNode;

}
template<typename T>
TNode<T>* TLinkedList<T>::mergeSortRecursive(TNode<T>* startNode, FCompare& comp, int length)
{
    if (length <= 1) {
        return startNode;
    }

    int leftLength = length / 2; //First half
    int rightLength = length - leftLength; //Second Half

    //Finds the middle node
    TNode<T>* middleNode = startNode;
    for (int i = 1; i < leftLength; i++) {
        middleNode = middleNode->GetNext();
    }

    //Sets first Node on the right side
    TNode<T>* rightNodeStart = middleNode->GetNext();

    //Cutts the list in two
    middleNode->SetNext(nullptr);


    TNode<T>* leftNode = mergeSortRecursive(startNode, comp, leftLength);
    TNode<T>* rightNode = mergeSortRecursive(rightNodeStart, comp, rightLength);

    return merge(leftNode, rightNode, comp);
}