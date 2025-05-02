#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will take damage every turn
 */
class BurnEffect : public LastingEffect {
    private:
        float damageMultiplier;
    public:
        BurnEffect(std::string name, std::string description, 
            int duration, bool isPhysical, bool isImmutable, float damageMultiplier);
        ~BurnEffect();
        std::shared_ptr<Effect> clone() const;
        bool onTurnStart(Unit* target) override;
};