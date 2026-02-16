#include "InvertebrateChecker.h"
#include "InvertebrateCreature.h"
#include "SpeciesDatabase.h"
#include <algorithm>
#include <cctype>

bool InvertebrateChecker::validate(SeaCreature* creature) {
    auto* ic = dynamic_cast<InvertebrateCreature*>(creature);
    if (!ic) return false;

    SpeciesDatabase db;
    db.loadFromCSVs("VertebrateLimits.csv", "InvertebrateLimits.csv");

    const SpeciesInfo* info = db.findExactSpecies(ic->getSpeciesName());
    if (!info) {
        reason = "Unknown or unsupported invertebrate species.";
        return false;
    }

    if (ic->getSize() < info->minSizeLimit) {
        reason = ic->getSpeciesName() + " must be at least " + std::to_string(info->minSizeLimit) + " cm.";
        return false;
    }

    if (ic->getSize() > info->maxSizeLimit) {
        reason = ic->getSpeciesName() + " must be no more than " + std::to_string(info->maxSizeLimit) + " cm.";
        return false;
    }

    if (info->mustReleaseIfEggs && ic->isCarryingEggs()) {
        reason = ic->getSpeciesName() + " carrying eggs must be released.";
        return false;
    }

    return true;
}

std::string InvertebrateChecker::getReason() const {
    return reason;
}
