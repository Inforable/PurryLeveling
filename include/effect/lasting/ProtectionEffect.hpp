#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes less damage, whether is physical or magical
 */
class ProtectionEffect : public LastingEffect {
private:
    float multiplier; 
public:
    ProtectionEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier);
    ~ProtectionEffect() override;
    std::shared_ptr<Effect> clone() const;
    int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
};