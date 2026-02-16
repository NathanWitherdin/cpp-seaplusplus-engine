#ifndef SEAPLUSPLUSENGINE_H
#define SEAPLUSPLUSENGINE_H

#include <string>
#include "SeaCreature.h"

class SeaPlusPlusEngine {
public:
    std::string validateCreature(SeaCreature* creature); // Returns a message: Keep or Release
};

#endif
