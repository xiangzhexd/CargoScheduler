#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

// serializers & loader
#include "FileManager.h"
#include "CsvParser.h"
#include "FreightSerializer.h"
#include "CargoSerializer.h"
#include "FreightCargoLoader.h"

// prompt & stores
#include "Prompt.h"
#include "FreightStorage.h"
#include "CargoStorage.h"
#include "SchedulerGenerator.h"

using std::cout; using std::endl;

int main() {
    // 1) build our serializers + loader (no default ctor)
    FileManager    fileMgr;
    CsvParser      csvParser;
    FreightSerializer freightSer(fileMgr, csvParser);
    CargoSerializer   cargoSer(fileMgr, csvParser);
    FreightCargoLoader loader(freightSer, cargoSer);  // <<— supply args

    // 2) concrete stores implementing IFreightStore/ICargoStore
    FreightStorage freightStore;
    CargoStorage   cargoStore;

    Prompt prompt;

    const std::string dataDir = "data";
    const std::string freightFile = dataDir + "/freights.txt";
    const std::string cargoFile = dataDir + "/cargos.txt";

    // auto‑load on startup
    try {
        loader.loadAll(freightFile, cargoFile, freightStore, cargoStore);
        cout << "Data loaded from " << freightFile
            << " and " << cargoFile << "\n";
    }
    catch (const std::exception& ex) {
        cout << "Warning: failed to load: " << ex.what() << "\n";
    }

    bool running = true;
    while (running) {
        switch (prompt.showMainMenuAndGetChoice()) {
        case 1:
            cout << "Load Data is automatic; skipping.\n";
            break;

        case 2:
            prompt.handleFreightCrud(freightStore, loader);
            break;

        case 3:
            prompt.handleCargoCrud(cargoStore, loader);
            break;

        case 4: {
            auto logic = prompt.askForSchedulingMethod();
            if (!logic) { cout << "Strategy error\n"; break; }

            SchedulerGenerator sched(
                static_cast<IFreightStore&>(freightStore),
                static_cast<ICargoStore&>(cargoStore),
                *logic
            );
            sched.generateSchedule();

            // pull results via listAll(), not getAll()
            auto fsp = freightStore.listAll();
            auto csp = cargoStore.listAll();

            std::vector<IFreight*> assignedFreights;
            std::vector<ICargo*>  unassignedCargo;
            std::unordered_map<std::string, bool> taken;

            for (auto& sp : fsp) {
                for (auto const& cid : sp->getAssignedCargoIds())
                    taken[cid] = true;
            }
            for (auto& sp : csp) {
                if (!taken[sp->getCargoId()])
                    unassignedCargo.push_back(sp.get());
            }
            // convert freights to raw pointers
            std::vector<IFreight*> freightsRaw;
            for (auto& sp : fsp) freightsRaw.push_back(sp.get());

            prompt.displayScheduleResults(freightsRaw, unassignedCargo);
            break;
        }

        case 5:
            loader.saveAll(freightFile, cargoFile, freightStore, cargoStore);
            cout << "Data saved.\n";
            break;

        case 0:
            running = false;
            cout << "Goodbye!\n";
            break;
        }
    }
    return 0;
}
