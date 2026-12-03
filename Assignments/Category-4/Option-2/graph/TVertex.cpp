//
// Created by sverre on 12/3/26.
//

#include "TVertex.h"
#include "TEdge.h"

TVertex::TVertex(const std::string& aName, int aIndex)
    : name(aName), index(aIndex), edges(new TLinkedList<TEdge>(true)) {}

TVertex::~TVertex() {
    delete edges;
}

void TVertex::AddEdge(TVertex* aTo, float aWeight) {
    edges->Append(new TEdge(aTo, aWeight));
}

const std::string& TVertex::GetName() const {
    return name;
}

int TVertex::GetIndex() const {
    return index;
}

TLinkedList<TEdge>* TVertex::GetEdges() const {
    return edges;
}
