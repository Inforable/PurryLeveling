#pragma once

#include "effect/Effect.hpp"

class HPStealEffect : public Effect {
    private:
        float damageMultiplier;
        float healMultiplier;
    public:
        HPStealEffect(std::string name, std::string description, float damageMultiplier = 1, float healMultiplier = 1, bool isPhysical = false, bool isBuff = false);
        ~HPStealEffect();
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};