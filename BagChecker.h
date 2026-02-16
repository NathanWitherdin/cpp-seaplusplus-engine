#ifndef BAGCHECKER_H
#define BAGCHECKER_H

#include "Angler.h"
#include "SpeciesDatabase.h"
#include <string>

class BagChecker {
private:
    std::string reason;

public:
    bool validateBag(const Angler& angler, const SpeciesDatabase& db);
    std::string getReason() const;
};

#endif
