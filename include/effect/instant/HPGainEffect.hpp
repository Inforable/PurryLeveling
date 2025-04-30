#pragma once

#include "effect/Effect.hpp"

class HPGainEffect : public Effect {
    protected:
        float percentage; // Percentage of target HP or Percentage of Caster's STR/INT
        bool isHPBased;
    public:
        HPGainEffect(std::string name, std::string description, bool isPhysical, bool isBuff, int percentage, bool isHPBased);
        ~HPGainEffect() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;

};