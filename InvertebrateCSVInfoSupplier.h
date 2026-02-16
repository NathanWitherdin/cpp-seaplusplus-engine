#ifndef INVERTEBRATECSVINFOSUPPLIER_H
#define INVERTEBRATECSVINFOSUPPLIER_H

#include "SeaPlusPlusInfoSupplier.h"
#include <string>
#include <vector>

class InvertebrateCSVInfoSupplier : public SeaPlusPlusInfoSupplier {
private:
    std::string filename;

public:
    explicit InvertebrateCSVInfoSupplier(const std::string& file);
    std::vector<SeaCreature*> loadCreatures() override;
};

#endif
