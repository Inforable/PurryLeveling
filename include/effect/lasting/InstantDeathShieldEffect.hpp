#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect will take 40% max HP as damage instead on instant death
 */
class InstantDeathShieldEffect : public LastingEffect {
public:
    InstantDeathShieldEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, bool isBadFated);
    ~InstantDeathShieldEffect() override;
    std::shared_ptr<Effect> clone() const;
    bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) override;
};