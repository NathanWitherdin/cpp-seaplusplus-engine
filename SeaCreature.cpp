#include "SeaCreature.h"

SeaCreature::SeaCreature(const std::string& speciesName, float size, bool carryingEggs)
    : speciesName(speciesName), size(size), carryingEggs(carryingEggs) {}

std::string SeaCreature::getSpeciesName() const {
    return speciesName;
}

float SeaCreature::getSize() const {
    return size;
}

bool SeaCreature::isCarryingEggs() const {
    return carryingEggs;
}
