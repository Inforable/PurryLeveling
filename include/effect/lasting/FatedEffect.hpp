#pragma once

#include "LastingEffect.hpp"

/**
 * @brief Unit with this effect cannot be purified
 */
class FatedEffect : public LastingEffect {
public:
    FatedEffect(std::string name, std::string description, int duration, bool isPhysical = true);
    ~FatedEffect() override;

    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
    bool onTurnStart(Unit* target) override;
    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
    bool onEffectTaken(Unit* target, Effect* effect) override;
};