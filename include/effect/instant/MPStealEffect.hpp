#pragma once

#include "effect/Effect.hpp"


class MPStealEffect : public Effect {
    private:
        float multiplier;
        bool isMPBased; // Effect based on current target's MP or percentage of caster's STR/INT
    public:
        MPStealEffect(std::string name, std::string description, float multiplier = 1, bool isMPBased = false);
        ~MPStealEffect() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};