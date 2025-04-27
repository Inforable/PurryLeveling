#include "effect/Effect.hpp"
#include "unit/Unit.hpp"

Effect::Effect(std::string name, std::string description, bool isPhysical, bool isBuff) : name(name), description(description), isPhysical(isPhysical), isBuff(isBuff) {
}

Effect::~Effect() {
}

std::string Effect::getName() const {
    return name;
}

std::string Effect::getDescription() const {
    return description;
}

bool Effect::getIsPhysical() const {
    return isPhysical;
}

bool Effect::getIsBuff() const {
    return isBuff;
}

