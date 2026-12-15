#pragma once
#include <functional>
#include "TLinkedList.hpp"
#include "TEdge.hpp"

template <typename T>
class TVertex {
private:
    T data;
    int index;
    TLinkedList<TEdge<T>>* edges;

public:
    TVertex(const T& aData, int aIndex);
    ~TVertex();

    TVertex(const TVertex&) = delete;
    TVertex& operator=(const TVertex&) = delete;

    void AddEdge(TVertex<T>* aTo, float aWeight);
    void ForEachEdge(const std::function<void(TEdge<T>*)>& aAction) const;

    const T& GetData() const;
    int GetIndex() const;
    int GetEdgeCount() const;
};

template <typename T>
TVertex<T>::TVertex(const T& aData, int aIndex)
    : data(aData), index(aIndex), edges(new TLinkedList<TEdge<T>>(true)) {}

template <typename T>
TVertex<T>::~TVertex() {
    delete edges;
}

//Complexity: Time O(1), Space O(1)
template <typename T>
void TVertex<T>::AddEdge(TVertex<T>* aTo, float aWeight) {
    if (aTo == nullptr) {
        return;
    }
    edges->Append(new TEdge<T>(this, aTo, aWeight));
}

//Complexity: Time O(d), d = number of outgoing edges, Space O(1)
template <typename T>
void TVertex<T>::ForEachEdge(const std::function<void(TEdge<T>*)>& aAction) const {
    TNode<TEdge<T>>* tail = edges->GetTail();
    for (TNode<TEdge<T>>* node = edges->GetHead()->GetNext(); node != tail; node = node->GetNext()) {
        aAction(node->GetData());
    }
}

template <typename T>
const T& TVertex<T>::GetData() const {
    return data;
}

template <typename T>
int TVertex<T>::GetIndex() const {
    return index;
}

template <typename T>
int TVertex<T>::GetEdgeCount() const {
    return edges->GetCount();
}
