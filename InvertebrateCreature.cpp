#include "InvertebrateCreature.h"

InvertebrateCreature::InvertebrateCreature(const std::string& speciesName, float size, bool carryingEggs, const std::string& type)
    : SeaCreature(speciesName, size, carryingEggs), type(type) {}

std::string InvertebrateCreature::getInvertebrateType() const {
    return type;
}

std::string InvertebrateCreature::getType() const {
    return "invertebrate";
}
