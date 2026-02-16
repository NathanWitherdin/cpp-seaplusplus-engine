#include "SeaPlusPlusEngine.h"
#include "VertebrateChecker.h"
#include "InvertebrateChecker.h"

std::string SeaPlusPlusEngine::validateCreature(SeaCreature* creature) {
    SeaChecker* checker = nullptr;

    if (creature->getType() == "vertebrate") {
        checker = new VertebrateChecker();
    } else if (creature->getType() == "invertebrate") {
        checker = new InvertebrateChecker();
    }

    if (checker) {
        bool valid = checker->validate(creature);
        std::string result = valid ? "You may keep this catch." : "You must release this catch.\nReason: " + checker->getReason();
        delete checker;
        return result;
    }

    return "Unknown creature type.";
}
