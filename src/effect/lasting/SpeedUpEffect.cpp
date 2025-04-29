#include "effect/lasting/SpeedUpEffect.hpp"
#include "unit/Unit.hpp"

SpeedUpEffect::SpeedUpEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::SPEED_UP, duration, isPhysical, isBuff, isImmutable), multiplier(multiplier)
{

}

SpeedUpEffect::~SpeedUpEffect() {
}

void SpeedUpEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, this)) {
        target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()*(1+multiplier)
            - 
            target->getBaseStats().getSPD()
        );
        target->addEffect(this);
    }
}

void SpeedUpEffect::remove(Unit* target) {
    target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()/(1+multiplier)
            -
            target->getBaseStats().getSPD()
        );
    target->removeEffect(this->name);
}