#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect will inflict Solar Eclipse on successful skill hit
 */
class DaybreakEffect : public LastingEffect {
public:
    DaybreakEffect();
    ~DaybreakEffect() override;
    std::shared_ptr<Effect> clone() const;
    void onSuccessfulSkillHit(Unit* caster, Unit* target) override;
    void onTurnEnd(Unit* host) override;
};

/**
 * @brief Unit with this effect will inflict Solar Eclipse on successful skill hit
 */
class SolarEclipseEffect : public LastingEffect {
    private:
        bool umbra = false; 
    public:
        SolarEclipseEffect();
        ~SolarEclipseEffect() override;
        std::shared_ptr<Effect> clone() const;
        int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical);
        bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) override;
};