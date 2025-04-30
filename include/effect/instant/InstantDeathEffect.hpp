#pragma once

#include "effect/Effect.hpp"

class InstantDeathEffect : public Effect {
    public:
        InstantDeathEffect();
        ~InstantDeathEffect() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};