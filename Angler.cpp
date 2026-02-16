#include "Angler.h"
#include "VertebrateCreature.h"
#include "InvertebrateCreature.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

Angler::Angler(const std::string& name) : name(name) {}

std::string Angler::getName() const {
    return name;
}

void Angler::addCatch(SeaCreature* creature) {
    bag.add(creature);
}

const Bag& Angler::getBag() const {
    return bag;
}

bool Angler::saveToFile(const std::string& filename) const {
    // Ensure directory exists
    std::filesystem::create_directories(std::filesystem::path(filename).parent_path());

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for saving: " << filename << "\n";
        return false;
    }

    file << name << "\n";
    for (const auto* creature : bag.getContents()) {
        file << creature->getSpeciesName() << ","
             << creature->getSize() << ","
             << (creature->isCarryingEggs() ? "true" : "false") << ",";

        if (creature->getType() == "vertebrate") {
            auto* vc = dynamic_cast<const VertebrateCreature*>(creature);
            file << vc->getVertebrateType();
        } else if (creature->getType() == "invertebrate") {
            auto* ic = dynamic_cast<const InvertebrateCreature*>(creature);
            file << ic->getInvertebrateType();
        }
        file << "\n";
    }

    file.close();
    return true;
}

Angler* Angler::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return nullptr;

    std::string line;
    std::getline(file, line);
    auto* angler = new Angler(line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string species, sizeStr, eggsStr, group;
        std::getline(ss, species, ',');
        std::getline(ss, sizeStr, ',');
        std::getline(ss, eggsStr, ',');
        std::getline(ss, group, ',');

        float size = std::stof(sizeStr);
        bool eggs = (eggsStr == "true");

        SeaCreature* creature;
        if (group == "fish" || group == "shark" || group == "eel") {
            creature = new VertebrateCreature(species, size, false, group);
        } else {
            creature = new InvertebrateCreature(species, size, eggs, group);
        }

        angler->addCatch(creature);
    }

    file.close();
    return angler;
}
