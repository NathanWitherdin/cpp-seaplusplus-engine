#ifndef VERTEBRATECREATURE_H
#define VERTEBRATECREATURE_H

#include "SeaCreature.h"

class VertebrateCreature : public SeaCreature {
private:
    std::string type;  // e.g., "fish", "shark", etc.

public:
    VertebrateCreature(const std::string& speciesName, float size, bool carryingEggs, const std::string& type);

    std::string getVertebrateType() const;
    std::string getType() const override; // implementation of pure virtual method
};

#endif
