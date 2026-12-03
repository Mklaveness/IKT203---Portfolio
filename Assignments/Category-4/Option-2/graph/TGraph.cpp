//
// Created by sverre on 12/3/26.
//
//the graph is directed
#include "TGraph.h"
#include "TVertex.h"

TGraph::TGraph()
    : vertices(nullptr), vertexCount(0) {}

TGraph::~TGraph() {
    for (int i = 0; i < vertexCount; i++) {
        delete vertices[i];
    }
    delete[] vertices;
}

void TGraph::Reserve(int aCount) {
    vertices = new TVertex*[aCount]{};
    vertexCount = aCount;
}

void TGraph::AddVertex(const std::string& aName, int aIndex) {
    if (aIndex < 0 || aIndex >= vertexCount) {
        return;
    }
    vertices[aIndex] = new TVertex(aName, aIndex);
}

bool TGraph::AddEdge(const std::string& aFrom, const std::string& aTo, float aWeight) {
    TVertex* from = FindVertex(aFrom);
    TVertex* to = FindVertex(aTo);

    if (from == nullptr || to == nullptr) {
        return false;
    }

    from->AddEdge(to, aWeight);
    return true;
}