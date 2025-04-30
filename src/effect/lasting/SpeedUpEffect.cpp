#include "effect/lasting/SpeedUpEffect.hpp"
#include "unit/Unit.hpp"

SpeedUpEffect::SpeedUpEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::SPEED_UP, duration, true, isBuff, isImmutable), multiplier(multiplier)
{

}

SpeedUpEffect::SpeedUpEffect(int duration, float multiplier)
        : LastingEffect("Speed Up", "Increases speed temporarily", 
            EffectTag::SPEED_UP, duration, false, true, false),
        multiplier(multiplier)
    {}
SpeedUpEffect::~SpeedUpEffect() {
}

std::shared_ptr<Effect> SpeedUpEffect::clone() const {
    return std::make_shared<SpeedUpEffect>(*this);
}

void SpeedUpEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, std::make_shared<SpeedUpEffect>(*this))) {
        target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()*(1+multiplier)
            - 
            target->getBaseStats().getSPD()
        );
        target->addEffect(std::make_shared<SpeedUpEffect>(*this));
    }
}

void SpeedUpEffect::remove(Unit* target) {
    target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()/(1+multiplier)
            -
            target->getBaseStats().getSPD()
        );
    target->removeEffect(this->getName());
}