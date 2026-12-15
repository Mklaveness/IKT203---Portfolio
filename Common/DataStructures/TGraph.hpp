#pragma once
#include "TArray.hpp"
#include "TVertex.hpp"

template <typename T>
class TGraph {
private:
    TArray<TVertex<T>>* vertices;
    int edgeCount;

public:
    explicit TGraph(int aCapacity = 16);
    ~TGraph();

    TGraph(const TGraph&) = delete;
    TGraph& operator=(const TGraph&) = delete;

    TVertex<T>* AddVertex(const T& aData);
    bool AddEdge(const T& aFrom, const T& aTo, float aWeight);

    TVertex<T>* FindVertex(const T& aData) const;
    TVertex<T>* GetVertex(int aIndex) const;
    int GetVertexCount() const;
    int GetEdgeCount() const;
};


template <typename T>
TGraph<T>::TGraph(int aCapacity)
    : vertices(new TArray<TVertex<T>>(aCapacity, true)), edgeCount(0) {}

template <typename T>
TGraph<T>::~TGraph() {
    delete vertices;
}

//Complexity: Time O(V), Space O(1)
template <typename T>
TVertex<T>* TGraph<T>::AddVertex(const T& aData) {
    TVertex<T>* existing = FindVertex(aData);
    if (existing != nullptr) {
        return existing;
    }
    TVertex<T>* vertex = new TVertex<T>(aData, vertices->GetSize());
    vertices->Add(vertex);
    return vertex;
}

//Complexity: Time O(V), Space O(1)
template <typename T>
bool TGraph<T>::AddEdge(const T& aFrom, const T& aTo, float aWeight) {
    TVertex<T>* from = FindVertex(aFrom);
    TVertex<T>* to = FindVertex(aTo);
    if (from == nullptr || to == nullptr) {
        return false;
    }
    from->AddEdge(to, aWeight);
    edgeCount++;
    return true;
}

//Complexity: Time O(V), Space O(1)
template <typename T>
TVertex<T>* TGraph<T>::FindVertex(const T& aData) const {
    for (int i = 0; i < vertices->GetSize(); i++) {
        TVertex<T>* vertex = vertices->GetData(i);
        if (vertex->GetData() == aData) {
            return vertex;
        }
    }
    return nullptr;
}

template <typename T>
TVertex<T>* TGraph<T>::GetVertex(int aIndex) const {
    return vertices->GetData(aIndex);
}

template <typename T>
int TGraph<T>::GetVertexCount() const {
    return vertices->GetSize();
}

template <typename T>
int TGraph<T>::GetEdgeCount() const {
    return edgeCount;
}
