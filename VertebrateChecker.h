#ifndef VERTEBRATECHECKER_H
#define VERTEBRATECHECKER_H

#include "SeaChecker.h"
#include "SpeciesDatabase.h"

class VertebrateChecker : public SeaChecker {
private:
    std::string reason;

public:
    bool validate(SeaCreature* creature) override;
    std::string getReason() const override;
};

#endif
