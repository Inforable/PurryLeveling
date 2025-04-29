#include "effect/LastingEffect.hpp"
#include "unit/Unit.hpp"
#include <exception>
#include <iostream>

LastingEffect::LastingEffect(std::string name, std::string description, EffectTag effectTag, int duration, bool isPhysical, bool isBuff, bool isImmutable) 
    : Effect(name, description, effectTag, isPhysical, isBuff), duration(duration), remainingDuration(duration), isImmutable(isImmutable){
}

LastingEffect::~LastingEffect() {
}

void LastingEffect::apply(Unit* caster, Unit* target) {
    std::cout << caster->getName();
    std::cout << target->getName();
    std::cout << this->getName();
    // Apply the effect to the target unit
    std::cout <<"masuk10" <<std::endl;
    if (caster == nullptr || target == nullptr) {
        std::cerr << "ERROR: Caster or Target is null!" << std::endl;
        return;
    }
    if (target->onEffectTaken(caster, this)) {
        target->addEffect(this);
    }
}

void LastingEffect::remove(Unit* target) {
    target->removeEffect(this);
}

void LastingEffect::decrementDuration() {
    if (remainingDuration > 0) {
        remainingDuration--;
    }
}

bool LastingEffect::isExpired() const {
    return remainingDuration <= 0;
}


bool LastingEffect::onEffectTaken(Unit*target, Effect* effect) {
    return true;
}

void LastingEffect::onEffectDispersed(Unit* target, bool isPurify) {
    if (!isImmutable && !isBuff && isPurify) remove(target);
    if (!isImmutable && isBuff && !isPurify) remove(target);
}

bool LastingEffect::onTurnStart(Unit* target) {
    return true;
}
void LastingEffect::onTurnEnd(Unit* target) {
    decrementDuration();
    if (remainingDuration == 0) {
        remove(target);
    }
}
int LastingEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
    return damage;
}

int LastingEffect::onHealTaken(Unit* caster, Unit* target, int healAmount) {


    return healAmount;
}