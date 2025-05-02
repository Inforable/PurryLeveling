#ifndef _IMMORTALITY_EFFECT_HPP_
#define _IMMORTALITY_EFFECT_HPP_

#include "effect/LastingEffect.hpp"

class ImmortalityEffect : public LastingEffect {
public:
    ImmortalityEffect(std::string name, std::string description, int duration, bool isImmutable = true);
    ~ImmortalityEffect();
    std::shared_ptr<Effect> clone() const override;
    int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
};

#endif // _IMMORTALITY_EFFECT_HPP_
