#ifndef SPECIESINFO_H
#define SPECIESINFO_H

#include <string>

struct SpeciesInfo {
    std::string name;
    std::string group;
    float minSizeLimit = 0;
    float maxSizeLimit = 0;
    int bagLimit = 0;               // ✅ Renamed from individualLimit to match CSV
    int groupLimit = 0;
    std::string bagUnit;
    std::string groupUnit;
    bool mustReleaseIfEggs = false;
    bool isVertebrate = false;
    std::string notes;
    std::string type; // "vertebrate" or "invertebrate"
};

#endif
