#ifndef _IMMUNITY_EFFECT_HPP_
#define _IMMUNITY_EFFECT_HPP_

#include "effect/LastingEffect.hpp"

class ImmunityEffect : public LastingEffect {
private:
    EffectTag immuneTo;

public:
    ImmunityEffect(std::string name, std::string description, int duration, EffectTag immuneTo);
    ~ImmunityEffect();
    std::shared_ptr<Effect> clone() const override;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
    bool onTurnStart(Unit* target) override;
    void onTurnEnd(Unit* target) override;
    int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
    bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) override;
};

#endif // _IMMUNITY_EFFECT_HPP_
