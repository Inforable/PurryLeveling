#pragma once

#include "Effect.hpp"

class Disperse : public Effect {
    public:
        Disperse(std::string name, std::string description, bool isPhysical = true);
        ~Disperse() override;

        void apply(Unit* caster, Unit* target) override;
};