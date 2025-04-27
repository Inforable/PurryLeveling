#pragma once

#include "Effect.hpp"

class Disperse : public Effect {
    protected:
        bool isPurify;
    public:
        Disperse(std::string name, std::string description, bool isPhysical = true, bool isBuff = true, bool isPurify = true);
        ~Disperse();

        void apply(Unit* caster, Unit* target) override;
};