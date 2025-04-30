#include "effect/lasting/WeakenEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <iostream>

WeakenEffect::WeakenEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::WEAKEN, duration, false, false, isImmutable), multiplier(multiplier)
{

}

WeakenEffect::~WeakenEffect() {
}

std::shared_ptr<Effect> WeakenEffect::clone() const {
    return std::make_shared<WeakenEffect>(*this);
}

void WeakenEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, std::make_shared<WeakenEffect>(*this))) {
        std::cout << target->getEffectiveStats().getSTR() << std::endl;
        target->addEffect(std::make_shared<WeakenEffect>(*this));
        target->modifyUnitSTR
        (
            target->getEffectiveStats().getSTR()*(1-multiplier)
        );
        
        target->modifyUnitINT
        (
            target->getEffectiveStats().getINT()*(1-multiplier)
        );
        target->getBattleManager()->notifyEffectApplied(target, clone());
        std::cout << target->getEffectiveStats().getSTR() << std::endl;
    }
}

void WeakenEffect::remove(Unit* target) {
    target->modifyUnitSTR
        (
            target->getEffectiveStats().getSTR()/(1-multiplier)
        );
        
    target->modifyUnitINT
        (
            target->getEffectiveStats().getINT()/(1-multiplier)
        );
}