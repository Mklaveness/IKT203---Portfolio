//
// Created by mikae on 26.11.2026.
//

#ifndef MUSICPLAYER_TSTACK_H
#define MUSICPLAYER_TSTACK_H
#include<iostream>
using namespace std;

template<typename T>
class TStack {
private:
    static const int MAX_SIZE = 400;
    T* data[MAX_SIZE];
    int front = -1;

public:
    explicit TStack() = default;

    void Pop();
    T* Peek();
    void Push(T* item);
    bool IsEmpty();
    void ShowHistory();
};

template<typename T>
void TStack<T>::Pop() {
    if (IsEmpty()){cout << "stack emtpy could not pop"; return;}

    front--;
}

template<typename T>
T* TStack<T>::Peek() {
    if (IsEmpty()){cout << "stack empty could not pop"; return nullptr;}

    return data[front];
}

template<typename T>
void TStack<T>::Push(T* item) {
    if ((MAX_SIZE - 1) == front){cout << "Could not add to stack, stack full"; return;}

    data[++front] = item;
}

template<typename T>
bool TStack<T>::IsEmpty() {
    if (front == -1) {return true;}
    else{return false;}
}

template<typename T>
void TStack<T>::ShowHistory() {
    if (IsEmpty()){cout << "no elements to show: list is empty"; return;}
    for (int i = front; i < front; i++) {
        int j = 1;
        cout << j++ << ". " << *data[i] << "\n";
    }
}

#endif //MUSICPLAYER_TSTACK_H