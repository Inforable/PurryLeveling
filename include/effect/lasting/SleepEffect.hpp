#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will skip its turn, but wake up on damage taken.
 */
class SleepEffect : public LastingEffect {
    public:
        SleepEffect(std::string name, std::string description, 
            int duration, bool isBuff, bool isImmutable);
        ~SleepEffect() override;
        std::shared_ptr<Effect> clone() const;
        int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
        bool onTurnStart(Unit* target) override;
};