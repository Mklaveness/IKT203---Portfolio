//
// Created by sverre on 12/3/26.
//

#ifndef IKT203_PORTFOLIO_TEDGE_H
#define IKT203_PORTFOLIO_TEDGE_H



class TVertex;

class TEdge {
public:
    TEdge(TVertex* aTo, float aWeight);

    TVertex* GetTo() const;
    float GetWeight() const;

private:
    TVertex* to; //hvor kanten når
    float weight; //kostnad
};

#endif //IKT203_PORTFOLIO_TEDGE_H