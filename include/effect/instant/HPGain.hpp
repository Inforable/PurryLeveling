#pragma once

#include "Effect.hpp"

class HPGainEffect : public Effect {
    private:
        int percentage; // Percentage of target HP or Percentage of Caster's STR/INT
        bool isHPBased;
    public:
        HPGainEffect();
        HPGainEffect(std::string name, std::string description, int percentage, bool isHPBased = false);
        ~HPGainEffect() override;
        void apply(Unit* caster, Unit* target) override;
};