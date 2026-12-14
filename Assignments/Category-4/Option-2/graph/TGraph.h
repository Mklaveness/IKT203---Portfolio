//
// Created by sverre on 12/3/26.
//

#ifndef IKT203_PORTFOLIO_TGRAPH_H
#define IKT203_PORTFOLIO_TGRAPH_H
#include <string>
class TVertex;
class TGraph {
    TVertex** vertices;
    int vertexCount;
public:
    TGraph();
    ~TGraph();
    TGraph(const TGraph&) = delete;
    TGraph& operator=(const TGraph&) = delete;

    void Reserve(int aCount);
    void AddVertex(const std::string& aName, int aIndex);
    bool AddEdge(const std::string& aFrom, const std::string& aTo, float aWeight);

    TVertex* FindVertex(const std::string& aName) const;
    TVertex* GetVertex(int aIndex) const;
    int GetVertexCount() const;


};

#endif //IKT203_PORTFOLIO_TGRAPH_H