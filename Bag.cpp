#include "Bag.h"

void Bag::add(SeaCreature* creature) {
    contents.push_back(creature);
}

const std::vector<SeaCreature*>& Bag::getContents() const {
    return contents;
}
