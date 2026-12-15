#include "RoutingUI.h"

#include <iomanip>
#include <iostream>
#include "DataStructures/TStack.hpp"
#include "MiscUtils/Dijkstra.h"

static const std::string DefaultGlobalSource = "Seoul Hub";

TRoutingUI::TRoutingUI(TNetwork* aGlobalNetwork)
    : globalNetwork(aGlobalNetwork),
      globalSource(nullptr) {
    if (globalNetwork != nullptr) {
        globalSource = globalNetwork->FindVertex(DefaultGlobalSource);
        if (globalSource == nullptr) {
            globalSource = globalNetwork->GetVertex(0);
        }
    }
}

void TRoutingUI::Run() {
    if (globalNetwork == nullptr || globalSource == nullptr) {
        std::cout << "The global network could not be loaded." << std::endl;
        return;
    }

    while (true) {
        PrintMenu();
        int choice = ReadNumber();
        if (!std::cin) {
            return;
        }
        switch (choice) {
            case 1:
                ShowNetwork(*globalNetwork);
                break;
            case 2:
                globalSource = SelectSource(*globalNetwork, globalSource);
                break;
            case 3:
                ShowDijkstraRoutes();
                break;
            case 4:
                return;
            default:
                std::cout << "Invalid choice." << std::endl;
                continue;
        }
        WaitForEnter();
    }
}

void TRoutingUI::PrintMenu() const {
    std::cout << std::endl
              << "Global Broadcast Multicast Router" << std::endl
              << "Source hub: " << globalSource->GetData() << std::endl
              << "Select an option:" << std::endl
              << "1. Show global network (adjacency list)" << std::endl
              << "2. Change source hub" << std::endl
              << "3. Show routing table (Dijkstra)" << std::endl
              << "4. Exit" << std::endl
              << "Enter your choice: ";
}

void TRoutingUI::ShowNetwork(const TNetwork& aNetwork) const {
    std::cout << std::endl << "Network: " << aNetwork.GetVertexCount() << " hubs, "
              << aNetwork.GetEdgeCount() << " links" << std::endl;

    for (int i = 0; i < aNetwork.GetVertexCount(); i++) {
        THub* hub = aNetwork.GetVertex(i);
        std::cout << std::left << std::setw(18) << hub->GetData() << "->";
        if (hub->GetEdgeCount() == 0) {
            std::cout << " (no outgoing links)";
        }
        hub->ForEachEdge([](TEdge<std::string>* aEdge) {
            std::cout << " " << aEdge->GetTo()->GetData() << " (" << aEdge->GetWeight() << ")";
        });
        std::cout << std::endl;
    }
}

void TRoutingUI::ShowDijkstraRoutes() const {
    if (TDijkstra<std::string>::HasNegativeEdge(*globalNetwork)) {
        std::cout << std::endl << "The network has negative link weights; Dijkstra cannot route it." << std::endl;
        return;
    }
    TRoutes* routes = TDijkstra<std::string>::Run(*globalNetwork, globalSource);
    std::cout << std::endl << "Routing table (Dijkstra) from " << globalSource->GetData() << std::endl;
    ShowRoutingTable(*globalNetwork, *routes);
    delete routes;
}

//Complexity: Time O(V^2) (BuildRoute is O(V) per destination), Space O(V)
void TRoutingUI::ShowRoutingTable(const TNetwork& aNetwork, const TRoutes& aRoutes) const {
    std::cout << std::left << std::setw(20) << "Destination" << std::right << std::setw(8) << "Cost"
              << "   Route" << std::endl
              << std::string(80, '-') << std::endl;

    for (int i = 0; i < aNetwork.GetVertexCount(); i++) {
        std::cout << std::left << std::setw(20) << aNetwork.GetVertex(i)->GetData() << std::right << std::setw(8);
        if (aRoutes.IsReachable(i)) {
            std::cout << aRoutes.GetCost(i) << "   " << BuildRoute(aNetwork, aRoutes, i);
        }
        else {
            std::cout << "-" << "   unreachable";
        }
        std::cout << std::endl;
    }
}

THub* TRoutingUI::SelectSource(const TNetwork& aNetwork, THub* aCurrent) const {
    std::cout << std::endl << "Select source hub (current: " << aCurrent->GetData() << ")" << std::endl;
    for (int i = 0; i < aNetwork.GetVertexCount(); i++) {
        std::cout << std::right << std::setw(3) << (i + 1) << ". " << aNetwork.GetVertex(i)->GetData() << std::endl;
    }
    std::cout << "  0. Keep current" << std::endl << "> ";

    int choice = ReadNumber();
    THub* selected = aNetwork.GetVertex(choice - 1);
    if (selected == nullptr) {
        if (choice != 0) {
            std::cout << "Invalid choice, keeping " << aCurrent->GetData() << "." << std::endl;
        }
        return aCurrent;
    }
    return selected;
}

//Complexity: Time O(V), Space O(V)
std::string TRoutingUI::BuildRoute(const TNetwork& aNetwork, const TRoutes& aRoutes, int aDestination) const {
    TStack<THub> route;
    int steps = 0;
    for (int i = aDestination; i != -1 && steps < aNetwork.GetVertexCount(); i = aRoutes.GetPrevious(i)) {
        route.Push(aNetwork.GetVertex(i));
        steps++;
    }

    std::string text;
    while (!route.IsEmpty()) {
        if (!text.empty()) {
            text += " -> ";
        }
        text += route.Peek()->GetData();
        route.Pop();
    }
    return text;
}

int TRoutingUI::ReadNumber() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 0;
    }
    try {
        return std::stoi(line);
    }
    catch (const std::exception&) {
        return -1;
    }
}

void TRoutingUI::WaitForEnter() {
    std::cout << std::endl << "Press enter to continue";
    std::string line;
    std::getline(std::cin, line);
}
