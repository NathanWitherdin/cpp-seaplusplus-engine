#ifndef BAG_H
#define BAG_H

#include <vector>
#include "SeaCreature.h"

class Bag {
private:
    std::vector<SeaCreature*> contents;

public:
    void add(SeaCreature* creature);
    const std::vector<SeaCreature*>& getContents() const;
};

#endif
