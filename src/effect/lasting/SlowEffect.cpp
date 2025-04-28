#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes turn slower
 */
class SlowEffect : public LastingEffect {
private:
    float multiplier; 
public:
    SlowEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable, float multiplier);
    ~SlowEffect() override;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
};

SlowEffect::SlowEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::SLOW, duration, isPhysical, isBuff, isImmutable), multiplier(multiplier);
{

}

SlowEffect::~SlowEffect() {
}

void SlowEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, this)) {
        target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()*(1-multiplier)
            - 
            target->getBaseStats().getSPD();
        );
        target->addEffect(this);
    }
}

void SlowEffect::remove(Unit* caster, Unit* target) {
    target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()/(1-multiplier)
            -
            target->getBaseStats().getSPD();
        );
    target->removeEffect(this);
}