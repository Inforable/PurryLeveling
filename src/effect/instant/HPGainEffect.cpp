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
    if (target->onEffectTaken(caster,clone())) {
        if (this->isHPBased) {
            int targetMaxHP = target->getEffectiveStats().getHPM();
            target->onHealTaken(caster, targetMaxHP*percentage);
        }
        else {
            if (isPhysical) {
                int casterSTR = target->getEffectiveStats().getSTR();
                target->onHealTaken(target, casterSTR*percentage);
            }
            int casterINT = target->getEffectiveStats().getINT();
            target->onHealTaken(caster, casterINT*percentage);
        }
    }
}