#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes less damage
 */
class ProtectionEffect : public LastingEffect {
private:
    float multiplier; 
public:
    ProtectionEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, float multiplier);
    ~ProtectionEffect() override;

    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
};