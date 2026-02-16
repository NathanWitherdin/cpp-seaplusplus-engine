#ifndef INVERTEBRATECHECKER_H
#define INVERTEBRATECHECKER_H

#include "SeaChecker.h"
#include "SpeciesDatabase.h"

class InvertebrateChecker : public SeaChecker {
private:
    std::string reason;

public:
    bool validate(SeaCreature* creature) override;
    std::string getReason() const override;
};

#endif
