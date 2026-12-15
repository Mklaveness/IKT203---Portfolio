#pragma once
#include "../DataStructures/TGraph.hpp"
#include "../DataStructures/TMinHeap.hpp"
#include "ShortestPaths.h"

template <typename T>
struct TRouteCandidate {
    TVertex<T>* vertex;
    float cost;
};

template <typename T>
class TDijkstra {
public:
    static TShortestPaths<T>* Run(const TGraph<T>& aGraph, TVertex<T>* aSource);
    static bool HasNegativeEdge(const TGraph<T>& aGraph);
};

//Complexity: Time O(V + E), Space O(1)
//Vvisits every vertex and every edge once
template <typename T>
bool TDijkstra<T>::HasNegativeEdge(const TGraph<T>& aGraph) {
    bool found = false;
    for (int i = 0; i < aGraph.GetVertexCount() && !found; i++) {
        aGraph.GetVertex(i)->ForEachEdge([&](TEdge<T>* aEdge) {
            if (aEdge->GetWeight() < 0.0f) {
                found = true;
            }
        });
    }
    return found;
}

//Complexity: Time O((V + E) log V), Space O(V + E)
//Every edge can push one candidate on the heap  with (O(log) each).
//Outdated candidates are skipped instead of removed
//so the heap can hold up to E items.
template <typename T>
TShortestPaths<T>* TDijkstra<T>::Run(const TGraph<T>& aGraph, TVertex<T>* aSource) {
    int vertexCount = aGraph.GetVertexCount();
    TShortestPaths<T>* result = new TShortestPaths<T>(aSource, vertexCount);
    if (aSource == nullptr || vertexCount == 0) {
        return result;
    }

    bool* finished = new bool[vertexCount]{};
    TMinHeap<TRouteCandidate<T>> queue(
        [](const TRouteCandidate<T>* a, const TRouteCandidate<T>* b) { return a->cost < b->cost; },
        true,
        vertexCount);

    result->SetCost(aSource->GetIndex(), 0.0f);
    queue.Push(new TRouteCandidate<T>{aSource, 0.0f});

    while (!queue.IsEmpty()) {
        TRouteCandidate<T>* candidate = queue.Pop();
        TVertex<T>* current = candidate->vertex;
        delete candidate;

        int currentIndex = current->GetIndex();
        if (finished[currentIndex]) {
            continue;
        }
        finished[currentIndex] = true;

        current->ForEachEdge([&](TEdge<T>* aEdge) {
            int nextIndex = aEdge->GetTo()->GetIndex();
            float newCost = result->GetCost(currentIndex) + aEdge->GetWeight();
            if (!finished[nextIndex] && newCost < result->GetCost(nextIndex)) {
                result->SetCost(nextIndex, newCost);
                result->SetPrevious(nextIndex, currentIndex);
                queue.Push(new TRouteCandidate<T>{aEdge->GetTo(), newCost});
            }
        });
    }

    delete[] finished;
    return result;
}
