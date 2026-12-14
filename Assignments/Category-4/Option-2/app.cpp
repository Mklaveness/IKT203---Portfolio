#include "app.h"

#include "StructureReader.h"
#include "graph/GraphLoader.h"
#include "UI/RoutingUI.h"

int RunApp([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
    TNetwork* globalNetwork = new TNetwork();
    TGraphLoader(globalNetwork).Load(GraphEsportGlobalFilePath);

    TRoutingUI ui(globalNetwork);
    ui.Run();

    delete globalNetwork;
    return 0;
}
