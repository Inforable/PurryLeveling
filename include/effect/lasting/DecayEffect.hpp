#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes less heal
 */
class DecayEffect : public LastingEffect {
private:
    float multiplier; 
public:
    DecayEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier);
    ~DecayEffect() override;
    std::shared_ptr<Effect> clone() const;
    int onHealTaken(Unit* caster, Unit* target, int damage) override;
};