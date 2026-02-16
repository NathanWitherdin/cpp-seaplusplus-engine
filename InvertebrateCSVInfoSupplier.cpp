#include "InvertebrateCSVInfoSupplier.h"
#include "InvertebrateCreature.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

InvertebrateCSVInfoSupplier::InvertebrateCSVInfoSupplier(const std::string& file)
    : filename(file) {}

std::vector<SeaCreature*> InvertebrateCSVInfoSupplier::loadCreatures() {
    std::vector<SeaCreature*> creatures;
    std::ifstream file(this->filename);

    if (!file.is_open()) {
        std::cerr << "Failed to open CSV file: " << this->filename << std::endl;
        return creatures;
    }

    std::string line;
    std::getline(file, line); // Skip header

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string species, sex, minStr, maxStr, bagLimitStr, bagUnit, group, groupLimitStr, groupUnit, eggsStr, notes;

        std::getline(ss, species, ',');
        std::getline(ss, sex, ',');
        std::getline(ss, minStr, ',');
        std::getline(ss, maxStr, ',');
        std::getline(ss, bagLimitStr, ',');
        std::getline(ss, bagUnit, ',');
        std::getline(ss, group, ',');
        std::getline(ss, groupLimitStr, ',');
        std::getline(ss, groupUnit, ',');
        std::getline(ss, eggsStr, ',');
        std::getline(ss, notes); // may include commas if quoted

        // Validate required fields
        if (species.empty()) {
            std::cerr << "Warning: Skipping invalid invertebrate row: " << line << "\n";
            continue;
        }

        float size = 0.0f;
        try {
            if (!minStr.empty()) size = std::stof(minStr);
        } catch (...) {
            std::cerr << "Invalid min size for: " << species << "\n";
        }

        bool carryingEggs = (eggsStr == "TRUE" || eggsStr == "true");

        // Use group or fallback
        if (group.empty()) group = "Other";

        // Create the invertebrate creature
        creatures.push_back(new InvertebrateCreature(species, size, carryingEggs, group));
    }

    file.close();
    return creatures;
}
