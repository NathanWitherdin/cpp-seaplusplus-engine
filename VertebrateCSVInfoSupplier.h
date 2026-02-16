#ifndef VERTEBRATECSVINFOSUPPLIER_H
#define VERTEBRATECSVINFOSUPPLIER_H

#include "SeaPlusPlusInfoSupplier.h"
#include <string>
#include <vector>

class VertebrateCSVInfoSupplier : public SeaPlusPlusInfoSupplier {
private:
    std::string filename;

public:
    explicit VertebrateCSVInfoSupplier(const std::string& file);
    std::vector<SeaCreature*> loadCreatures() override;
};

#endif
