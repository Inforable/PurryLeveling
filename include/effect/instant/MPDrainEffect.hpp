#pragma once

#include "effect/Effect.hpp"


class MPDrain : public Effect {
    private:
        int percentage;
        int isMPBased; // Effect based on current target's MP or percentage of caster's STR/INT
    public:
        MPDrain();
        MPDrain(std::string name, std::string description, int percentage, bool isMPBased = false);
        ~MPDrain() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
        int reduceMP(Unit* target);
};