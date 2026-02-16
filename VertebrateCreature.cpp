#include "VertebrateCreature.h"

VertebrateCreature::VertebrateCreature(const std::string& speciesName, float size, bool carryingEggs, const std::string& type)
    : SeaCreature(speciesName, size, carryingEggs), type(type) {}

std::string VertebrateCreature::getVertebrateType() const {
    return type;
}

std::string VertebrateCreature::getType() const {
    return "vertebrate";
}
