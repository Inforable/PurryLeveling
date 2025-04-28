#pragma once

#include "effect/Effect.hpp"

class InstantDeathEffect : public Effect {
    public:
        InstantDeathEffect();
        ~InstantDeathEffect() override;
        void apply(Unit* caster, Unit* target) override;
};