#pragma once
#include <limits>
#include "../DataStructures/TVertex.hpp"

template <typename T>
class TShortestPaths {
private:
    bool IsValid(int aIndex) const;

    TVertex<T>* source;
    int vertexCount;
    float* costs;
    int* previous;

public:
    static constexpr float Unreachable = std::numeric_limits<float>::infinity();

    TShortestPaths(TVertex<T>* aSource, int aVertexCount);
    ~TShortestPaths();

    TShortestPaths(const TShortestPaths&) = delete;
    TShortestPaths& operator=(const TShortestPaths&) = delete;

    TVertex<T>* GetSource() const;
    int GetVertexCount() const;
    float GetCost(int aIndex) const;
    int GetPrevious(int aIndex) const;
    bool IsReachable(int aIndex) const;

    void SetCost(int aIndex, float aCost);
    void SetPrevious(int aIndex, int aPrevious);
};

template <typename T>
TShortestPaths<T>::TShortestPaths(TVertex<T>* aSource, int aVertexCount)
    : source(aSource),
      vertexCount(aVertexCount > 0 ? aVertexCount : 0),
      costs(new float[vertexCount]),
      previous(new int[vertexCount]) {
    for (int i = 0; i < vertexCount; i++) {
        costs[i] = Unreachable;
        previous[i] = -1;
    }
}

template <typename T>
TShortestPaths<T>::~TShortestPaths() {
    delete[] costs;
    delete[] previous;
}

template <typename T>
TVertex<T>* TShortestPaths<T>::GetSource() const {
    return source;
}

template <typename T>
int TShortestPaths<T>::GetVertexCount() const {
    return vertexCount;
}

template <typename T>
float TShortestPaths<T>::GetCost(int aIndex) const {
    return IsValid(aIndex) ? costs[aIndex] : Unreachable;
}

template <typename T>
int TShortestPaths<T>::GetPrevious(int aIndex) const {
    return IsValid(aIndex) ? previous[aIndex] : -1;
}

template <typename T>
bool TShortestPaths<T>::IsReachable(int aIndex) const {
    return GetCost(aIndex) != Unreachable;
}

template <typename T>
void TShortestPaths<T>::SetCost(int aIndex, float aCost) {
    if (IsValid(aIndex)) {
        costs[aIndex] = aCost;
    }
}

template <typename T>
void TShortestPaths<T>::SetPrevious(int aIndex, int aPrevious) {
    if (IsValid(aIndex)) {
        previous[aIndex] = aPrevious;
    }
}

template <typename T>
bool TShortestPaths<T>::IsValid(int aIndex) const {
    return aIndex >= 0 && aIndex < vertexCount;
}
