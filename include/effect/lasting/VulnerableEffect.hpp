#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes multiplied damage
 */
class VulnerableEffect : public LastingEffect {
private:
    float multiplier; 
public:
    VulnerableEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, float multiplier);
    ~VulnerableEffect() override;

    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
};