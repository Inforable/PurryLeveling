#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes multiplied damage
 */
class VulnerableEffect : public LastingEffect {
private:
    float multiplier; 
public:
    VulnerableEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier);
    ~VulnerableEffect() override;
    std::shared_ptr<Effect> clone() const;
    int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
};