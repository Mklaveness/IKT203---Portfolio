

#ifndef IKT203_PORTFOLIO_GRAPHLOADER_H
#define IKT203_PORTFOLIO_GRAPHLOADER_H

#include <string>
#include "DataStructures/TGraph.hpp"

class TGraphLoader {
public:
    explicit TGraphLoader(TGraph<std::string>* aGraph);

    void Load(const std::string& aFilename);

private:
    bool OnNodeRead(int aIndex, int aTotalCount, const std::string& aNode);
    bool OnEdgeRead(int aIndex, int aTotalCount, const std::string& aFromNode, const std::string& aToNode, float aWeight);

    TGraph<std::string>* graph;
};

#endif //IKT203_PORTFOLIO_GRAPHLOADER_H
