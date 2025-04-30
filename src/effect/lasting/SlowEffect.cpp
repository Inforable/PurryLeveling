#include "effect/lasting/SlowEffect.hpp"
#include "unit/Unit.hpp"

SlowEffect::SlowEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::SLOW, duration, true, isBuff, isImmutable), multiplier(multiplier)
{

}

SlowEffect::~SlowEffect() {
}

std::shared_ptr<Effect> SlowEffect::clone() const {
    return std::make_shared<SlowEffect>(*this);
}

void SlowEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, std::make_shared<SlowEffect>(*this))) {
        target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()*(1-multiplier)
            - 
            target->getBaseStats().getSPD()
        );
        target->addEffect(std::make_shared<SlowEffect>(*this));
    }
}

void SlowEffect::remove(Unit* target) {
    target->getExtraStats().setSPD
        (
            target->getEffectiveStats().getSPD()/(1-multiplier)
            -
            target->getBaseStats().getSPD()
        );
    target->removeEffect(std::make_shared<SlowEffect>(*this));
}