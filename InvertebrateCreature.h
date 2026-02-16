#ifndef INVERTEBRATECREATURE_H
#define INVERTEBRATECREATURE_H

#include "SeaCreature.h"

class InvertebrateCreature : public SeaCreature {
private:
    std::string type;

public:
    InvertebrateCreature(const std::string& speciesName, float size, bool carryingEggs, const std::string& type);

    std::string getInvertebrateType() const;
    std::string getType() const override;
};

#endif
