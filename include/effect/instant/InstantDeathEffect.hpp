#pragma once

#include "Effect.hpp"

class InstantDeathEffect : public Effect {
    public:
        InstantDeathEffect(std::string name, std::string description, int duration, bool isPhysical = true);
        ~InstantDeathEffect() override;
        void apply(Unit* caster, Unit* target) override;
};