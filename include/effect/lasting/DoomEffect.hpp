#pragma once 

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect will get InstantDeath when this effect's duration reaches zero
 */
class DoomEffect : public LastingEffect {
public:
    DoomEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable);
    ~DoomEffect() override;
    void onTurnEnd(Unit* target) override;
};