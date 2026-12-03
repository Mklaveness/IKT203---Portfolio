//
// Created by sverre on 12/3/26.
//

#include "TEdge.h"

TEdge::TEdge(TVertex* aTo, float aWeight)
    : to(aTo), weight(aWeight) {/*bruker initaliseringsliste*/}

TVertex* TEdge::GetTo() const {
    return to;
}
float TEdge::GetWeight() const {
    return weight;
}