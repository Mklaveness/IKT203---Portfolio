//
// Created by sverre on 12/3/26.
//

#ifndef IKT203_PORTFOLIO_TVERTEX_H
#define IKT203_PORTFOLIO_TVERTEX_H

#include <string>
#include "DataStructures/TLinkedList.hpp"

class TEdge;

class TVertex {
public:
    TVertex(const std::string& aName, int aIndex);
    ~TVertex();

    TVertex(const TVertex&) = delete;
    TVertex& operator=(const TVertex&) = delete;

    void AddEdge(TVertex* aTo, float aWeight);
    const std::string& GetName() const;
    int GetIndex() const;
    TLinkedList<TEdge>* GetEdges() const;

private:
    std::string name;
    int index;
    TLinkedList<TEdge>* edges;
};

#endif