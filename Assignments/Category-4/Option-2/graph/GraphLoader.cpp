

#include "GraphLoader.h"
#include "StructureReader.h"
#include "DebugUtils.h"

TGraphLoader::TGraphLoader(TGraph<std::string>* aGraph)
    : graph(aGraph) {}

//Complexity: Time O(V^2 + E * V), Space O(V + E)
void TGraphLoader::Load(const std::string& aFilename) {
    if (graph == nullptr) {
        return;
    }

    FNodeRead onNodeRead = [this](const int aIndex, const int aTotalCount, const std::string& aNode) {
        return OnNodeRead(aIndex, aTotalCount, aNode);
    };
    FEdgeRead onEdgeRead = [this](const int aIndex, const int aTotalCount, const std::string& aFromNode,
                                  const std::string& aToNode, float aWeight) {
        return OnEdgeRead(aIndex, aTotalCount, aFromNode, aToNode, aWeight);
    };

    ReadGraphFromFile(aFilename, onNodeRead, onEdgeRead);
}

bool TGraphLoader::OnNodeRead([[maybe_unused]] int aIndex, [[maybe_unused]] int aTotalCount, const std::string& aNode) {
    graph->AddVertex(aNode);
    return true;
}

bool TGraphLoader::OnEdgeRead([[maybe_unused]] int aIndex, [[maybe_unused]] int aTotalCount, const std::string& aFromNode,
                              const std::string& aToNode, float aWeight) {
    if (!graph->AddEdge(aFromNode, aToNode, aWeight)) {
        debugText(Debug::ELevel::Warning, "GraphLoader: Skipped edge '{}' -> '{}', unknown node", aFromNode, aToNode);
    }
    return true;
}
