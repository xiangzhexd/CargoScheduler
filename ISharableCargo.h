#pragma once



/// Defines share-ability rule between two cargos
class ICargo;
class ISharableCargo {
public:
    virtual ~ISharableCargo() = default;

    /// Returns true if this cargo can share space with other
    virtual bool canShareWith(const ICargo& other) const = 0;
};
