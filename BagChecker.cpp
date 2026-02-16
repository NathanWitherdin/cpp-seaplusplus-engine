#include "BagChecker.h"
#include "VertebrateCreature.h"
#include "InvertebrateCreature.h"
#include <unordered_map>

bool BagChecker::validateBag(const Angler& angler, const SpeciesDatabase& db) {
    std::unordered_map<std::string, int> speciesCounts;
    std::unordered_map<std::string, int> groupCounts;

    // Count creatures in bag
    for (const auto& creature : angler.getBag().getContents()) {
        std::string species = creature->getSpeciesName();
        std::string group = "unknown";

        const SpeciesInfo* info = db.findExactSpecies(species);
        if (!info) continue;

        group = info->group;

        speciesCounts[species]++;
        groupCounts[group]++;
    }

    // Validate species limits
    for (const auto& [species, count] : speciesCounts) {
        const SpeciesInfo* info = db.findExactSpecies(species);
        if (info && info->bagLimit > 0 && count > info->bagLimit) {
            reason = "Exceeded individual limit for " + species + " (limit: " + std::to_string(info->bagLimit) + ")";
            return false;
        }
    }

    // Validate group limits
    for (const auto& [group, count] : groupCounts) {
        for (const auto& info : db.getAllSpecies()) {
            if (info.group == group && info.groupLimit > 0 && count > info.groupLimit) {
                reason = "Exceeded group limit for group '" + group + "' (limit: " + std::to_string(info.groupLimit) + ")";
                return false;
            }
        }
    }

    return true;
}

std::string BagChecker::getReason() const {
    return reason;
}
