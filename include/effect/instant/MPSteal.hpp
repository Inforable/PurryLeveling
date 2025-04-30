#pragma once

#include "effect/Effect.hpp"


class MPSteal : public Effect {
    private:
        int percentage;
        int isMPBased; // Effect based on current target's MP or percentage of caster's STR/INT
    public:
        MPSteal();
        MPSteal(std::string name, std::string description, int percentage, bool isMPBased = false);
        ~MPSteal() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
        int reduceMP(Unit* target);
};