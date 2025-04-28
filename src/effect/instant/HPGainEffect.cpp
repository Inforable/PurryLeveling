#include "HPGainEffect.hpp"

HPGainEffect::HPGainEffect(std::string name, std::string description, int percentage, bool isHPBased = false) :
    InstantEffect(name, description, EffectTag::HP_GAIN, isPhysical), percentage(percentage), isHPBased(isHPBased)
{
}

HPGainEffect::~HPGainEffect() {}

HPGainEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster,this)) {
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