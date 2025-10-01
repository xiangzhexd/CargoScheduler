#include "FreightCargoLoader.h"

void FreightCargoLoader::loadAll(
    const std::string& freightPath,
    const std::string& cargoPath,
    IFreightStore& freightStore,
    ICargoStore& cargoStore)
{
    // 1) Clear out existing freights & cargos
    for (auto& sp : freightStore.listAll()) {
        freightStore.remove(sp->getFreightId());
    }
    for (auto& sp : cargoStore.listAll()) {
        cargoStore.remove(sp->getCargoId());
    }

    // 2) Deserialize new items
    auto freightUPs = freightSer_.loadFreights(freightPath);
    auto cargoUPs = cargoSer_.loadCargos(cargoPath);

    // 3) Insert into stores
    for (auto& up : freightUPs) {
        // FreightSerializer returns unique_ptr<IFreight>,
        // store expects shared_ptr<IFreight>
        freightStore.add(std::move(up));
    }
    for (auto& up : cargoUPs) {
        cargoStore.add(std::move(up));
    }
}

void FreightCargoLoader::saveAll(
    const std::string& freightPath,
    const std::string& cargoPath,
    const IFreightStore& freightStore,
    const ICargoStore& cargoStore)
{
    // 1) Extract pointers from the store
    std::vector<IFreight*> freightPtrs;
    for (auto& sp : freightStore.listAll()) {
        freightPtrs.push_back(sp.get());
    }
    std::vector<ICargo*> cargoPtrs;
    for (auto& sp : cargoStore.listAll()) {
        cargoPtrs.push_back(sp.get());
    }

    // 2) Serialize out
    freightSer_.saveFreights(freightPath, freightPtrs);
    cargoSer_.saveCargos(cargoPath, cargoPtrs);
}
