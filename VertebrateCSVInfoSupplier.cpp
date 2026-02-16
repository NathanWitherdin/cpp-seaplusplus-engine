#include "VertebrateCSVInfoSupplier.h"
#include "VertebrateCreature.h"
#include <fstream>
#include <sstream>
#include <iostream>

VertebrateCSVInfoSupplier::VertebrateCSVInfoSupplier(const std::string& file)
    : filename(file) {}

std::vector<SeaCreature*> VertebrateCSVInfoSupplier::loadCreatures() {
    std::vector<SeaCreature*> creatures;
    std::ifstream fileStream(filename);

    if (!fileStream.is_open()) {
        std::cerr << "Failed to open CSV file: " << filename << std::endl;
        return creatures;
    }

    std::string line;
    std::getline(fileStream, line); // skip header

    while (std::getline(fileStream, line)) {
        std::stringstream ss(line);
        std::string species, group, sizeStr, indivLimitStr, groupLimitStr, notes;

        std::getline(ss, species, ',');
        std::getline(ss, group, ',');
        std::getline(ss, sizeStr, ',');
        std::getline(ss, indivLimitStr, ',');
        std::getline(ss, groupLimitStr, ',');
        std::getline(ss, notes, ',');

        float size = 0.0f;
        try {
            if (!sizeStr.empty())
                size = std::stof(sizeStr);
        } catch (...) {
            std::cerr << "Invalid size for " << species << ": " << sizeStr << std::endl;
        }

        // Construct a creature object with CSV data
        creatures.push_back(new VertebrateCreature(species, size, false, group));
    }

    fileStream.close();
    return creatures;
}
