#include "VertebrateChecker.h"
#include "VertebrateCreature.h"
#include "SpeciesDatabase.h"

bool VertebrateChecker::validate(SeaCreature* creature) {
    auto* vc = dynamic_cast<VertebrateCreature*>(creature);
    if (!vc) {
        reason = "Invalid creature type for vertebrate checker.";
        return false;
    }

    SpeciesDatabase db;
    db.loadFromCSVs("VertebrateLimits.csv", "InvertebrateLimits.csv");
    const SpeciesInfo* info = db.findExactSpecies(vc->getSpeciesName());

    if (!info) {
        reason = "Unknown or unsupported vertebrate species.";
        return false;
    }

    if (creature->getSize() < info->minSizeLimit) {
        reason = info->name + " must be at least " + std::to_string(info->minSizeLimit) + " cm.";
        return false;
    }

    return true;
}

std::string VertebrateChecker::getReason() const {
    return reason;
}
