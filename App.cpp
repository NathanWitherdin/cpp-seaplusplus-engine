#include "App.h"
#include "SeaCreature.h"
#include "VertebrateCreature.h"
#include "InvertebrateCreature.h"
#include "SeaPlusPlusEngine.h"
#include "Angler.h"
#include "SpeciesDatabase.h"
#include "BagChecker.h"

#include <iostream>
#include <limits>
#include <filesystem>
namespace fs = std::filesystem;

std::vector<std::string> listSavedAnglers(const std::string& directory = "saved_anglers") {
    std::vector<std::string> anglers;
    if (!fs::exists(directory)) return anglers;
    for (const auto& entry : fs::directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            std::string filename = entry.path().filename().string();
            if (filename.ends_with(".txt")) {
                anglers.push_back(filename.substr(0, filename.size() - 4)); // remove .txt
            }
        }
    }
    return anglers;
}

void App::run() {
    fs::create_directory("saved_anglers");

    while (true) {
        std::cout << "\nWelcome to Sea++\n";
        std::cout << "Type 'exit' at any time to exit the program.\n";
        std::cout << "\nWould you like to:\n"
                  << "  [1] Start a new angler\n"
                  << "  [2] Load angler from file\n"
                  << "  [3] Delete a saved angler\n"
                  << "Enter choice: ";

        std::string input;
        std::getline(std::cin, input);
        if (input == "exit") break;

        int menuChoice;
        try { menuChoice = std::stoi(input); }
        catch (...) { continue; }

        Angler* angler = nullptr;
        std::string name;

        if (menuChoice == 3) {
            auto files = listSavedAnglers();
            if (files.empty()) {
                std::cout << "No saved anglers to delete.\n";
                continue;
            }

            std::cout << "\nSelect a saved angler to delete:\n";
            for (size_t i = 0; i < files.size(); ++i)
                std::cout << "  [" << i + 1 << "] " << files[i] << "\n";
            std::cout << "  [0] Cancel\nEnter your choice: ";
            std::getline(std::cin, input);
            if (input == "exit") break;

            int delChoice = std::stoi(input);
            if (delChoice > 0 && delChoice <= static_cast<int>(files.size())) {
                std::string filepath = "saved_anglers/" + files[delChoice - 1] + ".txt";
                fs::remove(filepath);
                std::cout << "Deleted " << files[delChoice - 1] << ".\n";
            }
            continue;
        }

        if (menuChoice == 2) {
            auto files = listSavedAnglers();
            if (files.empty()) {
                std::cout << "No saved anglers found. Starting new angler.\n";
                std::cout << "Enter your name: ";
                std::getline(std::cin, name);
                if (name == "exit") break;
                angler = new Angler(name);
            } else {
                std::cout << "\nSelect a saved angler:\n";
                for (size_t i = 0; i < files.size(); ++i)
                    std::cout << "  [" << i + 1 << "] " << files[i] << "\n";
                std::cout << "  [0] Start new angler\nEnter your choice: ";
                std::getline(std::cin, input);
                if (input == "exit") break;

                int anglerChoice = std::stoi(input);
                if (anglerChoice <= 0 || anglerChoice > static_cast<int>(files.size())) {
                    std::cout << "Enter your name: ";
                    std::getline(std::cin, name);
                    if (name == "exit") break;
                    angler = new Angler(name);
                } else {
                    name = files[anglerChoice - 1];
                    angler = Angler::loadFromFile("saved_anglers/" + name + ".txt");
                    if (!angler) {
                        std::cout << "Failed to load angler. Starting new angler.\n";
                        std::getline(std::cin >> std::ws, name);
                        angler = new Angler(name);
                    }
                }
            }
        } else {
            std::cout << "\nEnter your name: ";
            std::getline(std::cin, name);
            if (name == "exit") break;
            angler = new Angler(name);
        }

        // Load database
        SpeciesDatabase db;
        db.loadFromCSVs("VertebrateLimits.csv", "InvertebrateLimits.csv");

        std::string inputSpecies;
        std::cout << "\nEnter species name: ";
        std::getline(std::cin, inputSpecies);
        if (inputSpecies == "exit") break;

        auto matches = db.findSimilarSpecies(inputSpecies);
        const SpeciesInfo* selectedInfo = nullptr;

        if (matches.empty()) {
            std::cout << "No matching species found. Exiting.\n";
            delete angler;
            continue;
        } else if (matches.size() == 1) {
            selectedInfo = &matches[0];
        } else {
            std::cout << "\nDid you mean:\n";
            for (size_t i = 0; i < matches.size(); ++i)
                std::cout << "  [" << i + 1 << "] " << matches[i].name << "\n";
            std::cout << "Select a number: ";
            std::getline(std::cin, input);
            if (input == "exit") break;

            int choice = std::stoi(input);
            if (choice < 1 || choice > static_cast<int>(matches.size())) {
                std::cout << "Invalid choice.\n";
                delete angler;
                continue;
            }
            selectedInfo = &matches[choice - 1];
        }

        std::cout << "\nEnter size (cm): ";
        std::getline(std::cin, input);
        if (input == "exit") break;
        float size = std::stof(input);

        bool carryingEggs = false;
        if (selectedInfo->type == "invertebrate") {
            std::cout << "Is it carrying eggs? (y/n): ";
            std::getline(std::cin, input);
            if (input == "exit") break;
            carryingEggs = (input == "y" || input == "Y");
        }

        SeaCreature* creature = selectedInfo->type == "vertebrate"
            ? static_cast<SeaCreature*>(new VertebrateCreature(selectedInfo->name, size, false, selectedInfo->group))
            : static_cast<SeaCreature*>(new InvertebrateCreature(selectedInfo->name, size, carryingEggs, selectedInfo->group));

        angler->addCatch(creature);

        SeaPlusPlusEngine engine;
        std::string result = engine.validateCreature(creature);
        std::cout << "\n" << result << "\n";

        BagChecker checker;
        if (!checker.validateBag(*angler, db))
            std::cout << "Bag Error: " << checker.getReason() << "\n";
        else
            std::cout << "Bag is valid.\n";

        std::cout << "\nWould you like to save your angler? (y/n): ";
        std::getline(std::cin, input);
        if (input == "exit") break;

        if (input == "y" || input == "Y") {
            std::string filePath = "saved_anglers/" + angler->getName() + ".txt";
            if (angler->saveToFile(filePath))
                std::cout << "Angler saved to " << filePath << "\n";
            else
                std::cout << "Failed to save angler.\n";
        }

        delete creature;
        delete angler;
    }
}
