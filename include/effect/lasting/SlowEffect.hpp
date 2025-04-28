#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes turn slower
 */
class SlowEffect : public LastingEffect {
private:
    float multiplier; 
public:
    SlowEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, float multiplier);
    ~SlowEffect() override;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
};