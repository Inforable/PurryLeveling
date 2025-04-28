#pragma once

#include "effect/Effect.hpp"

class DisperseEffect : public Effect {
    protected:
        bool isPurify;
    public:
        DisperseEffect(std::string name, std::string description, bool isPhysical = true, bool isBuff = true, bool isPurify = true);
        ~DisperseEffect();
        DisperseEffect::getIsPurify() const;

        void apply(Unit* caster, Unit* target) override;
};