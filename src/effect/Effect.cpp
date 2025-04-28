#include "effect/Effect.hpp"
#include "unit/Unit.hpp"

Effect::Effect(std::string name, std::string description, EffectTag effectTag, bool isPhysical, bool isBuff) : name(name), description(description), effectTag(effectTag), isPhysical(isPhysical), isBuff(isBuff) {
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

EffectTag Effect::getEffectTag() const {
    return effectTag;
}
