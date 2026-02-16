#ifndef ANGLER_H
#define ANGLER_H

#include <string>
#include "Bag.h"

class Angler {
private:
    std::string name;
    Bag bag;

public:
    explicit Angler(const std::string& name);

    std::string getName() const;
    void addCatch(SeaCreature* creature);
    const Bag& getBag() const;

    bool saveToFile(const std::string& filename) const;
    static Angler* loadFromFile(const std::string& filename);
};

#endif
