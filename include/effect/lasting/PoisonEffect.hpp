#pragma once

#include "effect/LastingEffect.hpp"


/**
 * @brief Unit with this effect will take damage every turn
 */
class PoisonEffect : public LastingEffect {
    public:
        float percentage;
        int damage;
    private:
        PoisonEffect(std::string name, std::string description, 
            int duration, float percentage, int damage, bool isPhysical = true, bool isImmutable);
        ~PoisonEffect() override;
        void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
    bool onTurnStart(Unit* target) override;
};