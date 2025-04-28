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
            int duration, bool isPhysical, bool isBuff, bool isImmutable, float damageMultiplier);
        ~PoisonEffect();
        void apply(Unit* caster, Unit* target) override;
        bool onTurnStart(Unit* target) override;
};