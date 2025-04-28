#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes turn faster
 */
class SpeedUpEffect : public LastingEffect {
private:
    float multiplier; 
public:
    SpeedUpEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, float multiplier);
    ~SpeedUpEffect() override;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
};