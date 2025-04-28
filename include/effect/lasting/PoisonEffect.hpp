#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will take damage every turn
 */
class PoisonEffect : public LastingEffect {
    private:
        float damageMultiplier;
        int damage;
    public:
        PoisonEffect(std::string name, std::string description, 
            int duration, bool isPhysical = true, bool isImmutable, float damageMultiplier, int damage);
        ~PoisonEffect() override;
        void apply(Unit* caster, Unit* target) override;
        bool onTurnStart(Unit* target) override;
};