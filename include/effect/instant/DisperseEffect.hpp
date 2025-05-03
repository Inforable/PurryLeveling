#pragma once

#include "effect/Effect.hpp"

class DisperseEffect : public Effect {
    public:
        DisperseEffect(std::string name, std::string description, bool isPhysical = false, bool isBuff = false);
        ~DisperseEffect();
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};