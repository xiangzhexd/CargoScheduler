// Prompt.cpp
#include "Prompt.h"
#include "SchedulerFactory.h"

#include "FreightFactory.h"         // ¡û for FreightFactory::create(...)
#include "CargoFactory.h"           // ¡û for CargoFactory::create(...)
#include "IFreightStore.h"
#include "ICargoStore.h"
#include "Freight.h"
#include "Cargo.h"
#include "FreightCargoLoader.h"
#include "IValidatableFreight.h"  // <<¡ª for validation
#include "IValidatableCargo.h"    // <<¡ª for validation

#include <iostream>
#include <limits>

const std::string Prompt::defaultFreightFilepath = "data/freights.txt";
const std::string Prompt::defaultCargoFilepath = "data/cargos.txt";

// --- Main Menu UI ---
int Prompt::showMainMenuAndGetChoice() const {
    std::cout << "\n==== Freight Cargo Scheduler ====\n"
        << "1. Load Data\n"
        << "2. Manage Freight\n"
        << "3. Manage Cargo\n"
        << "4. Generate Schedule\n"
        << "5. Save Data\n"
        << "0. Exit\n"
        << "Enter choice: ";
    return askForMenuChoice(0, 5);
}

// --- Strategy Selection ---
std::unique_ptr<ISchedulerLogic> Prompt::askForSchedulingMethod() {
    std::cout << "Choose scheduling strategy:\n"
        << "1) Destination Group\n"
        << "2) Consolidation\n"
        << "Enter choice: ";

    int choice = askForMenuChoice(1, 2);
    auto strat = (choice == 2
        ? SchedulerStrategy::Consolidation
        : SchedulerStrategy::DestinationGroup);

    auto logic = SchedulerFactory::create(strat);
    if (!logic) {
        std::cerr << "Unknown strategy; defaulting to DestinationGroup\n";
        logic = SchedulerFactory::create(SchedulerStrategy::DestinationGroup);
    }
    return logic;
}

// --- File Path Prompt ---
std::string Prompt::askForFilePath(const std::string& msg) const {
    std::cout << msg;
    std::string path;
    std::getline(std::cin, path);
    return path;
}

// --- Safe Integer Input ---
int Prompt::askForMenuChoice(int min, int max) const {
    int choice;
    while (true) {
        if (!(std::cin >> choice) || choice < min || choice > max) {
            std::cout << "Invalid input. Enter a number between "
                << min << " and " << max << ": ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
    }
}

// --- Freight CRUD Handler ---
void Prompt::handleFreightCrud(IFreightStore& fs,
    FreightCargoLoader& loader) const
{
    std::cout << "\n--- Freight Management ---\n"
        << "1. Add Freight\n"
        << "2. Edit Freight\n"
        << "3. Delete Freight\n"
        << "Enter choice: ";
    int choice = askForMenuChoice(1, 3);

    if (choice == 1) {
        try {
            auto freight = askForFreightDetails();
            fs.add(std::move(freight));
            std::cout << "Freight added.\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    else if (choice == 2) {
        std::string id = getIdFromUser("Freight");
        try {
            auto updated = askForFreightDetails();
            if (fs.update(id, std::move(updated)))
                std::cout << "Freight updated.\n";
            else
                std::cout << "Not found: " << id << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    else { // choice == 3
        std::string id = getIdFromUser("Freight");
        if (fs.remove(id))
            std::cout << "Freight deleted.\n";
        else
            std::cout << "Not found: " << id << "\n";
    }
}

// --- Cargo CRUD Handler ---
void Prompt::handleCargoCrud(ICargoStore& cs,
    FreightCargoLoader& loader) const
{
    std::cout << "\n--- Cargo Management ---\n"
        << "1. Add Cargo\n"
        << "2. Edit Cargo\n"
        << "3. Delete Cargo\n"
        << "Enter choice: ";
    int choice = askForMenuChoice(1, 3);

    if (choice == 1) {
        try {
            auto cargo = askForCargoDetails();
            cs.add(std::move(cargo));
            std::cout << "Cargo added.\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    else if (choice == 2) {
        std::string id = getIdFromUser("Cargo");
        try {
            auto updated = askForCargoDetails();
            if (cs.update(id, std::move(updated)))
                std::cout << "Cargo updated.\n";
            else
                std::cout << "Not found: " << id << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    else { // choice == 3
        std::string id = getIdFromUser("Cargo");
        if (cs.remove(id))
            std::cout << "Cargo deleted.\n";
        else
            std::cout << "Not found: " << id << "\n";
    }
}

// --- Freight Details Prompt (100% Open/Closed) ---
std::shared_ptr<IFreight> Prompt::askForFreightDetails() const {
    std::string id, loc, time, typeCode;
    double      cap;

    std::cout << "ID (Fxx): ";         std::getline(std::cin, id);
    std::cout << "Location: ";          std::getline(std::cin, loc);
    std::cout << "Ready Time (HHMM): "; std::getline(std::cin, time);
    std::cout << "Capacity: ";          std::cin >> cap;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Type code (e.g. N, H, R, M): ";
    std::getline(std::cin, typeCode);

    // Build token vector in the exact order your factory expects:
    std::vector<std::string> tokens = {
        id,
        loc,
        time,
        std::to_string(cap),
        typeCode
    };

    // Delegate to the factory¡ªno Prompt changes needed for new types
    auto up = FreightFactory::create(typeCode, tokens);
    if (!up) {
        throw std::runtime_error("Unknown freight type code: " + typeCode);
    }
    if (!up->isValid()) {
        throw std::invalid_argument("Freight data invalid");
    }

    // Convert to shared_ptr and return interface
    return std::shared_ptr<IFreight>(std::move(up));
}

// --- Cargo Details Prompt ---
std::shared_ptr<ICargo> Prompt::askForCargoDetails() const {
    std::string id, loc, time, typeCode;
    double      unit;

    std::cout << "ID (Cxx): ";            std::getline(std::cin, id);
    std::cout << "Destination: ";          std::getline(std::cin, loc);
    std::cout << "Delivery Time (HHMM): "; std::getline(std::cin, time);
    std::cout << "Unit Size: ";            std::cin >> unit;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Type code(MM for minimover, CC for cargo cruiser and MC for mega carrier): ";
    std::getline(std::cin, typeCode);

    std::vector<std::string> tokens = {
        id,
        loc,
        time,
        std::to_string(unit),
        typeCode
    };

    auto up = CargoFactory::create(typeCode, tokens);
    if (!up) {
        throw std::runtime_error("Unknown cargo type code: " + typeCode);
    }
    if (!up->isValid()) {
        throw std::invalid_argument("Cargo data invalid");
    }

    return std::shared_ptr<ICargo>(std::move(up));
}

// --- ID Prompt ---
std::string Prompt::getIdFromUser(const std::string& ent) const {
    std::cout << "Enter " << ent << " ID: ";
    std::string id;
    std::getline(std::cin, id);
    return id;
}

// --- Display Schedule ---
void Prompt::displayScheduleResults(
    const std::vector<IFreight*>& freights,
    const std::vector<ICargo*>& unassigned) const
{
    std::cout << "\n=== Schedule ===\nAssigned:\n";
    for (auto* f : freights) {
        std::cout << f->getFreightType() << " "
            << f->getFreightId()
            << " (" << f->getUsedCapacity()
            << "/" << f->getFreightCapacity()
            << ") -> ";
        const auto& ids = f->getAssignedCargoIds();
        if (ids.empty()) {
            std::cout << "none\n";
        }
        else {
            for (size_t i = 0; i < ids.size(); ++i) {
                std::cout << ids[i]
                    << (i + 1 < ids.size() ? ", " : "\n");
            }
        }
    }
    std::cout << "\nUnassigned:\n";
    if (unassigned.empty()) {
        std::cout << "None\n";
    }
    else {
        for (auto* c : unassigned) {
            std::cout << "- " << c->getCargoId()
                << " (" << c->getCargoDeliverLocation()
                << ", " << c->getCargoDeliverTime()
                << ", " << c->getCargoType()
                << ")\n";
        }
    }
}
