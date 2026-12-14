#ifndef IKT203_PORTFOLIO_ROUTINGUI_H
#define IKT203_PORTFOLIO_ROUTINGUI_H

#include <string>
#include "DataStructures/TGraph.hpp"
#include "MiscUtils/ShortestPaths.h"

using TNetwork = TGraph<std::string>;
using THub = TVertex<std::string>;
using TRoutes = TShortestPaths<std::string>;

class TRoutingUI {
public:
    explicit TRoutingUI(TNetwork* aGlobalNetwork);

    void Run();

private:
    void PrintMenu() const;
    void ShowNetwork(const TNetwork& aNetwork) const;
    void ShowDijkstraRoutes() const;
    void ShowRoutingTable(const TNetwork& aNetwork, const TRoutes& aRoutes) const;

    THub* SelectSource(const TNetwork& aNetwork, THub* aCurrent) const;
    std::string BuildRoute(const TNetwork& aNetwork, const TRoutes& aRoutes, int aDestination) const;

    static int ReadNumber();
    static void WaitForEnter();

    TNetwork* globalNetwork;
    THub* globalSource;
};

#endif //IKT203_PORTFOLIO_ROUTINGUI_H
