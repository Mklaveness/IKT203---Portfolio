#pragma once

template <typename T>
class TVertex;

template <typename T>
class TEdge {
private:
    TVertex<T>* from;
    TVertex<T>* to;
    float weight;

public:
    TEdge(TVertex<T>* aFrom, TVertex<T>* aTo, float aWeight);

    TVertex<T>* GetFrom() const;
    TVertex<T>* GetTo() const;
    float GetWeight() const;
};

template <typename T>
TEdge<T>::TEdge(TVertex<T>* aFrom, TVertex<T>* aTo, float aWeight)
    : from(aFrom), to(aTo), weight(aWeight) {}

template <typename T>
TVertex<T>* TEdge<T>::GetFrom() const {
    return from;
}

template <typename T>
TVertex<T>* TEdge<T>::GetTo() const {
    return to;
}

template <typename T>
float TEdge<T>::GetWeight() const {
    return weight;
}
