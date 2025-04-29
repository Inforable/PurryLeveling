#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will skip its turn
 */
class StunEffect : public LastingEffect {
    public:
        StunEffect(std::string name, std::string description, 
            int duration, bool isPhysical, bool isBuff, bool isImmutable);
        ~StunEffect() override;
        bool onTurnStart(Unit* target) override;
};