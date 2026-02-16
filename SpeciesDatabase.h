#ifndef SPECIESDATABASE_H
#define SPECIESDATABASE_H

#include "SpeciesInfo.h"
#include <vector>
#include <string>

class SpeciesDatabase {
private:
    std::vector<SpeciesInfo> speciesList;

public:
    void loadFromCSVs(const std::string& vertebrateFile, const std::string& invertebrateFile);
    const SpeciesInfo* findExactSpecies(const std::string& name) const;
    std::vector<SpeciesInfo> findSimilarSpecies(const std::string& input) const;
    const std::vector<SpeciesInfo>& getAllSpecies() const;  // Only declaration here now
};

#endif
