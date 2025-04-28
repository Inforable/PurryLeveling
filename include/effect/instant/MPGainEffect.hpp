#pragma once

#include "effect/Effect.hpp"

class MPGainEffect : public Effect {
    private:
        int percentage;
        bool isMPBased;
    public:
        MPGainEffect();
        MPGainEffect(std::string name, std::string description, int percentage, bool isMPBased = false);
        ~MPGainEffect() override;
        void apply(Unit* caster, Unit* target) override;
};