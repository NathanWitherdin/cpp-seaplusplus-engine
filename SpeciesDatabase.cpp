#include "SpeciesDatabase.h"
#include "SpeciesInfo.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <set>

// Levenshtein distance algorithm
int levenshteinDistance(const std::string& s1, const std::string& s2) {
    size_t len1 = s1.size(), len2 = s2.size();
    std::vector<std::vector<int>> d(len1 + 1, std::vector<int>(len2 + 1));

    for (size_t i = 0; i <= len1; ++i) d[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= len2; ++j) d[0][j] = static_cast<int>(j);

    for (size_t i = 1; i <= len1; ++i) {
        for (size_t j = 1; j <= len2; ++j) {
            int cost = (tolower(s1[i - 1]) == tolower(s2[j - 1])) ? 0 : 1;
            d[i][j] = std::min({
                d[i - 1][j] + 1,
                d[i][j - 1] + 1,
                d[i - 1][j - 1] + cost
            });
        }
    }

    return d[len1][len2];
}

std::string toLower(const std::string& str) {
    std::string out = str;
    std::transform(out.begin(), out.end(), out.begin(), ::tolower);
    return out;
}

std::set<std::string> extractKeywords(const std::string& fullName) {
    std::set<std::string> keywords;
    std::string cleaned = toLower(fullName);
    std::string current;

    for (char c : cleaned) {
        if (std::isalnum(c)) {
            current += c;
        } else {
            if (!current.empty()) {
                keywords.insert(current);
                current.clear();
            }
        }
    }

    if (!current.empty()) {
        keywords.insert(current);
    }

    return keywords;
}

void SpeciesDatabase::loadFromCSVs(const std::string& vertebrateFile, const std::string& invertebrateFile) {
    speciesList.clear();

    // Load vertebrates
    std::ifstream vFile(vertebrateFile);
    std::string line;
    if (vFile.is_open()) {
        std::getline(vFile, line); // skip header
        while (std::getline(vFile, line)) {
            std::stringstream ss(line);
            SpeciesInfo info;
            std::string sizeStr, indivLimitStr, groupLimitStr;

            std::getline(ss, info.name, ',');
            std::getline(ss, info.group, ',');
            std::getline(ss, sizeStr, ',');
            std::getline(ss, indivLimitStr, ',');
            std::getline(ss, groupLimitStr, ',');
            std::getline(ss, info.notes, ',');

            try {
                info.minSizeLimit = sizeStr.empty() ? 0 : std::stof(sizeStr);
                info.bagLimit = indivLimitStr.empty() ? 0 : std::stoi(indivLimitStr);
                info.groupLimit = groupLimitStr.empty() ? 0 : std::stoi(groupLimitStr);
            } catch (...) {
                std::cerr << "Invalid vertebrate row: " << line << "\n";
                continue;
            }

            info.isVertebrate = true;
            info.type = "vertebrate";
            speciesList.push_back(info);
        }
    }

    // Load invertebrates
    std::ifstream iFile(invertebrateFile);
    if (iFile.is_open()) {
        std::getline(iFile, line); // skip header
        while (std::getline(iFile, line)) {
            std::stringstream ss(line);
            SpeciesInfo info;
            std::string sex, minStr, maxStr, indivLimitStr, groupLimitStr, carryingEggsStr;

            std::getline(ss, info.name, ',');
            std::getline(ss, sex, ',');
            std::getline(ss, minStr, ',');
            std::getline(ss, maxStr, ',');
            std::getline(ss, indivLimitStr, ',');
            std::getline(ss, info.bagUnit, ',');
            std::getline(ss, info.group, ',');
            std::getline(ss, groupLimitStr, ',');
            std::getline(ss, info.groupUnit, ',');
            std::getline(ss, carryingEggsStr, ',');
            std::getline(ss, info.notes, ',');

            try {
                info.minSizeLimit = minStr.empty() ? 0 : std::stof(minStr);
                info.maxSizeLimit = maxStr.empty() ? 9999 : std::stof(maxStr);
                info.bagLimit = indivLimitStr.empty() ? 0 : std::stoi(indivLimitStr);
                info.groupLimit = groupLimitStr.empty() ? 0 : std::stoi(groupLimitStr);
            } catch (...) {
                std::cerr << "Warning: Skipping invalid invertebrate row: " << line << "\n";
                continue;
            }

            info.mustReleaseIfEggs = (carryingEggsStr == "TRUE" || carryingEggsStr == "true");
            info.isVertebrate = false;
            info.type = "invertebrate";
            speciesList.push_back(info);
        }
    }
}

const SpeciesInfo* SpeciesDatabase::findExactSpecies(const std::string& name) const {
    for (const auto& info : speciesList) {
        if (info.name == name)
            return &info;
    }
    return nullptr;
}

std::vector<SpeciesInfo> SpeciesDatabase::findSimilarSpecies(const std::string& name) const {
    std::vector<SpeciesInfo> matches;
    std::string lowerInput = toLower(name);

    // First: try substring match
    for (const auto& info : speciesList) {
        std::string lowerName = toLower(info.name);
        if (lowerName.find(lowerInput) != std::string::npos) {
            matches.push_back(info);
        }
    }

    // Second: fuzzy match on keywords
    if (matches.empty()) {
        for (const auto& info : speciesList) {
            auto keywords = extractKeywords(info.name);
            for (const auto& word : keywords) {
                if (levenshteinDistance(lowerInput, word) <= 2) {
                    matches.push_back(info);
                    break;
                }
            }
        }
    }

    return matches;
}

const std::vector<SpeciesInfo>& SpeciesDatabase::getAllSpecies() const {
    return speciesList;
}
