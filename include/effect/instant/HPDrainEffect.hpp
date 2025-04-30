#pragma once

#include "effect/Effect.hpp"

class HPDrainEffect : public Effect {
    private:
        float multiplier = 1;
    public:
        HPDrainEffect(std::string name, std::string description, float multiplier = 1, bool isPhysical = false, bool isBuff = false);
        ~HPDrainEffect();
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};