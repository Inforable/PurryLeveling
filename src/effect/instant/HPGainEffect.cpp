#include "effect/instant/HPGainEffect.hpp"
#include "unit/Unit.hpp"

HPGainEffect::HPGainEffect(std::string name, std::string description, bool isPhysical, bool isBuff, int percentage, bool isHPBased = false) :
    Effect(name, description, EffectTag::HP_GAIN, isPhysical, isBuff), percentage(percentage), isHPBased(isHPBased)
{
}

HPGainEffect::~HPGainEffect() {}

std::shared_ptr<Effect> HPGainEffect::clone() const {
    return std::make_shared<HPGainEffect>(*this);
}

void HPGainEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster,std::make_shared<HPGainEffect>(*this))) {
        if (this->isHPBased) {
            int targetMaxHP = target->getBaseStats().getHPM();
            target->heal(targetMaxHP*percentage);
        }
        else {
            int casterINT = target->getBaseStats().getHPM();
            target->heal(casterINT*percentage);
        }
    }
}