#ifndef SEACREATURE_H
#define SEACREATURE_H

#include <string>

class SeaCreature {
protected:
    std::string speciesName;
    float size;
    bool carryingEggs;

public:
    SeaCreature(const std::string& speciesName, float size, bool carryingEggs);

    virtual ~SeaCreature() = default;

    std::string getSpeciesName() const;
    float getSize() const;
    bool isCarryingEggs() const;

    virtual std::string getType() const = 0; // pure virtual function
};

#endif
