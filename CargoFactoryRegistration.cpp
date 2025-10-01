// CargoFactoryRegistration.cpp
#include "CargoFactory.h"
#include "Cargo.h"
#include "HazardousCargo.h"
#include "PerishableCargo.h"

namespace {
    // This lambda runs at startup and registers all Cargo subclasses
    bool registered = [] {
        // HazardousCargo: id, time, location, unit, isHazard=true
        CargoFactory::registerType("H", [](const std::vector<std::string>& t) {
            double unit = 0.0;
            if (t.size() > 3) {
                try { unit = std::stod(t[3]); }
                catch (...) {}
            }
            return std::make_unique<HazardousCargo>(
                /*id*/       (t.size() > 0 ? t[0] : ""),
                /*time*/     (t.size() > 2 ? t[2] : ""),
                /*location*/ (t.size() > 1 ? t[1] : ""),
                /*unit*/     unit,
                /*isHazard*/ true
            );
            });

        // PerishableCargo: id, time, location, unit, expiry
        CargoFactory::registerType("P", [](const std::vector<std::string>& t) {
            double unit = 0.0;
            if (t.size() > 3) {
                try { unit = std::stod(t[3]); }
                catch (...) {}
            }
            std::string expiry = (t.size() > 4 ? t[4] : "");
            return std::make_unique<PerishableCargo>(
                /*id*/     (t.size() > 0 ? t[0] : ""),
                /*time*/   (t.size() > 2 ? t[2] : ""),
                /*location*/ (t.size() > 1 ? t[1] : ""),
                /*unit*/   unit,
                /*expiry*/ expiry
            );
            });

        // Default Cargo (typeCode = ""): id, time, location, unit
        CargoFactory::registerType("", [](const std::vector<std::string>& t) {
            double unit = 0.0;
            if (t.size() > 3) {
                try { unit = std::stod(t[3]); }
                catch (...) {}
            }
            return std::make_unique<Cargo>(
                /*id*/       (t.size() > 0 ? t[0] : ""),
                /*time*/     (t.size() > 2 ? t[2] : ""),
                /*location*/ (t.size() > 1 ? t[1] : ""),
                /*unit*/     unit,
                /*type*/     "Normal"
            );
            });

        return true;
        }();
}
