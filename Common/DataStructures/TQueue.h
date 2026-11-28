//
// Created by mikae on 15.11.2026.
//

#ifndef MUSICPLAYER_TQUEUE_H
#define MUSICPLAYER_TQUEUE_H
#include<iostream>
using namespace std;

template<typename T>
class TQueue {
private:
    static const int MAX_SIZE = 400;
    T* data[MAX_SIZE];
    int front = 0;
    int back = -1;

public:
    explicit TQueue() = default;

    void Enqueue(T* item);
    void Dequeue();
    T* Peek();
    bool IsEmpty() const;
};

template<typename T>
void TQueue<T>::Enqueue(T* item) {
    if (back == (MAX_SIZE - 1)) {
        cout <<  "Could not add item to list: queue full" << endl;
    }
    else {
        data[++back] = item;
    }
}

template<typename T>
void TQueue<T>::Dequeue() {
    if (IsEmpty()) {
        cout << "could not remove from list: list empty" << endl;
    }
    else {
        data[front++];
    }
}

template<typename T>
T* TQueue<T>::Peek() {
    if (IsEmpty()) {
        return nullptr;
    }
    else {
        return data[front];
    }
}

template<typename T>
bool TQueue<T>::IsEmpty() const{
    return front > back;
}




#endif //MUSICPLAYER_TQUEUE_H
