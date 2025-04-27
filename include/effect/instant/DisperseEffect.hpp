#pragma once

#include "Effect.hpp"

class DisperseEffect : public Effect {
    protected:
        bool isPurify;
    public:
        DisperseEffect(std::string name, std::string description, bool isPhysical = true, bool isBuff = true, bool isPurify = true);
        ~DisperseEffect();

        void apply(Unit* caster, Unit* target) override;
};