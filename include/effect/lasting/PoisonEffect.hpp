#pragma once

#include "LastingEffect.hpp"


/**
 * @brief Unit with this effect will take damage every turn
 */
class PoisonEffect : public LastingEffect {
    public:
        int percentage;
        int damage;
    private:
        PoisonEffect(std::string name, std::string description, 
            int duration, int percentage, int damage, bool isPhysical = true, bool isBuff);
        ~PoisonEffect() override;
        void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
    void onTurnStart(Unit* target) override;
    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
    bool onEffectTaken(Unit* target, Effect* effect) override;
};