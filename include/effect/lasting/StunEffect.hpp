#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will skip its turn
 */
class StunEffect : public LastingEffect {
    public:
        StunEffect(std::string name, std::string description, 
            int duration, bool isImmutable);
        ~StunEffect() override;
        std::shared_ptr<Effect> clone() const;
        bool onTurnStart(Unit* target) override;
};