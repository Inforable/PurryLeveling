#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will skip its turn
 */
class StunEffect : public LastingEffect {
    private:
        float percentage;
        int damage;
    public:
        StunEffect(std::string name, std::string description, 
            int duration, float percentage, int damage, bool isPhysical = true, bool isImmutable);
        ~StunEffect() override;
        bool onTurnStart(Unit* target) override;
};