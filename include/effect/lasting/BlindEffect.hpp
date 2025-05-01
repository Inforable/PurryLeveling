#ifndef _BLIND_EFFECT_HPP_
#define _BLIND_EFFECT_HPP_

#include "effect/LastingEffect.hpp"

class BlindEffect : public LastingEffect {
private:
    int missChanceIncrease;

public:
    BlindEffect(std::string name, std::string description, int duration, int missChanceIncrease);
    std::shared_ptr<Effect> clone() const override;
    bool onTurnStart(Unit* target) override;
    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
    float modifyOutgoingMultiplier(Unit* caster, float baseMultiplier) const;
};

#endif // _BLIND_EFFECT_HPP_