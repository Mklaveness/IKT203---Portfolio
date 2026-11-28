//
// Created by mikae on 10.11.2026.
//

#ifndef MUSICPLAYER_TNODE_H
#define MUSICPLAYER_TNODE_H

//nodes for a doubly linked list
//generalized with template
template<typename T>
class TNode {
private:
    //pointer to data / class
    T* data;
    //pinter to next node
    TNode<T>* next;
    //pointer to previous node
    TNode<T>* previous;

public:
    //constructor that sets value of node
    TNode(T* d);

    //getters
    T* GetData();
    TNode<T>* GetNext();
    TNode<T>* GetPrev();

    //setters
    void SetNext(TNode<T>* node);
    void SetPrev(TNode<T>* node);
    void SetData(T* d);
};

//contructor
template<typename T>
TNode<T>::TNode(T* d) : data(d), next(nullptr), previous(nullptr){}

//returns the pointer to the class
template<typename T>
T* TNode<T>::GetData() {
    return data;
}
//returns pointer to next node
template<typename T>
TNode<T>* TNode<T>::GetNext() {
    return next;
}
//returns pinter to prev node
template<typename T>
TNode<T>* TNode<T>::GetPrev() {
    return previous;
}

//set next node from parameter
template<typename T>
void TNode<T>::SetNext(TNode<T>* node) {
    next = node;
}
//set prev frm parameter
template<typename T>
void TNode<T>::SetPrev(TNode<T>* node) {
    previous = node;
}

//set the data pointer to point to class
template<typename T>
void TNode<T>::SetData(T* d) {
    data = d;
}



#endif //MUSICPLAYER_TNODE_H
