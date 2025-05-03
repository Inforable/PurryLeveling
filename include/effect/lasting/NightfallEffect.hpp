#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect will inflict Lunar Eclipse on successful skill hit
 */
class NightfallEffect : public LastingEffect {
public:
    NightfallEffect();
    ~NightfallEffect() override;
    std::shared_ptr<Effect> clone() const;
    void onSuccessfulSkillHit(Unit* caster, Unit* target) override;
    void onTurnEnd(Unit* host) override;
};

class LunarEclipseEffect : public LastingEffect {
    private:
        bool umbra = false; 
    public:
        LunarEclipseEffect();
        ~LunarEclipseEffect() override;
        std::shared_ptr<Effect> clone() const;
        void apply(Unit* caster, Unit* target);
        void remove(Unit* caster, Unit* target);
        bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) override;
};