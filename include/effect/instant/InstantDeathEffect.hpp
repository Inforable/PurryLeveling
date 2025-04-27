#pragma once

#include "effect/Effect.hpp"

class InstantDeathEffect : public Effect {
    public:
        InstantDeathEffect();
        InstantDeathEffect(std::string name, std::string description, int duration, bool isPhysical = true);
        ~InstantDeathEffect() override;
        void apply(Unit* caster, Unit* target) override;
};