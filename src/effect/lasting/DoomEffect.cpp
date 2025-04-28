#pragma once 

#include "effect/lasting/DoomEffect.hpp"

DoomEffect::DoomEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable)
: LastingEffect(name, description, EffectTag::DOOM, duration, isPhysical, isBuff, isImmutable);
{

}
DoomEffect::~DoomEffect() override;
void DoomEffect::onTurnEnd(Unit* target) {
    decrementDuration();
    if (remainingDuration == 0) {
        InstantDeathEffect instantDeath();
        instantDeath.apply(nullptr, target);
        remove(target);
    }
}