#ifndef SEACHECKER_H
#define SEACHECKER_H

#include "SeaCreature.h"
#include <string>

class SeaChecker {
public:
    virtual ~SeaChecker() = default;

    virtual bool validate(SeaCreature* creature) = 0;
    virtual std::string getReason() const = 0;
};

#endif
