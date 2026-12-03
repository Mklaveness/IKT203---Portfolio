#pragma once
#include "DataStructures/TLinkedList.hpp"
#include "CompareFunctions.h"
//Merge Sort

template<typename T>
class TMergeSort {
public:


    static void Sort(TLinkedList<T>& list, const FCompareFunction<T>& comp);

    private:
    static TNode<T>* mergeSortRecursive(TNode<T>* startNode,int length, const FCompareFunction<T> & comp);
    static TNode<T>* merge(TNode<T>* leftNode, TNode<T>* rightNode, const FCompareFunction<T>& comp);
};


template<typename T>
void TMergeSort<T>::Sort(TLinkedList<T>& list, const FCompareFunction<T>& comp)
{
    int count = list.GetCount();
    TNode<T>* head = list.GetHead();
    TNode<T>* tail = list.GetTail();

    if (count <= 0) return;

    //Cuts off the tail temporary
    TNode<T>* lastNode = tail->GetPrev();
    lastNode->SetNext(nullptr);

    //Sets the dummy node to the first node after it has been sorted
    head->SetNext(mergeSortRecursive(head->GetNext(), count, comp));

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
TNode<T>* TMergeSort<T>::merge(TNode<T>* leftNode, TNode<T>* rightNode, const FCompareFunction<T>& comp)
{
    //Checks if any nodes are empty
    if (leftNode == nullptr) { return rightNode; }
    if (rightNode == nullptr) { return leftNode; }


    //Sets the new startNode to either the left node or the right node
    TNode<T>* newStartNode;
    //If the right node comes before the left node, it becomes the new start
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
TNode<T>* TMergeSort<T>::mergeSortRecursive(TNode<T>* startNode, int length, const FCompareFunction<T>& comp)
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


    TNode<T>* leftNode = mergeSortRecursive(startNode, leftLength, comp);
    TNode<T>* rightNode = mergeSortRecursive(rightNodeStart, rightLength, comp);

    return merge(leftNode, rightNode, comp);
}