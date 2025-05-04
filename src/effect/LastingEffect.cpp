#include "effect/LastingEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <exception>
#include <iostream>

LastingEffect::LastingEffect(std::string name, std::string description, EffectTag effectTag, int duration, bool isPhysical, bool isBuff, bool isImmutable) 
    : Effect(name, description, effectTag, isPhysical, isBuff), duration(duration), remainingDuration(duration), isImmutable(isImmutable){
}

LastingEffect::~LastingEffect() {
}

std::shared_ptr<Effect> LastingEffect::clone() const {
    return std::make_shared<LastingEffect>(*this);
}

void LastingEffect::apply(Unit* caster, Unit* target) {
    // std::cout << caster->getName();
    // std::cout << target->getName();
    // std::cout << this->getName();
    // Apply the effect to the target unit
    // std::cout <<"masuk10" << std::endl;
    if (caster == nullptr || target == nullptr) {
        std::cerr << "ERROR: Caster or Target is null!" << std::endl;
        return;
    }
    if (target->onEffectTaken(caster, clone())) {
        target->addEffect(std::dynamic_pointer_cast<LastingEffect>(clone()));
    }
}

void LastingEffect::remove(Unit* target) {
    // target->removeEffect(this->getName());
}

void LastingEffect::decrementDuration() {
    if (remainingDuration > 0) {
        remainingDuration--;
    }
}

bool LastingEffect::isExpired() const {
    return remainingDuration <= 0;
}


bool LastingEffect::onEffectTaken(Unit*target, std::shared_ptr<Effect> effect) {
    return true;
}

void LastingEffect::onEffectDispersed(Unit* target, bool isPurify) {
    if (!isImmutable && !isBuff && isPurify) remainingDuration = 0;
    if (!isImmutable && isBuff && !isPurify) remainingDuration = 0;
}

bool LastingEffect::onTurnStart(Unit* target) {
    return true;
}
void LastingEffect::onTurnEnd(Unit* target) {
    decrementDuration();
}
int LastingEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    return damage;
}

int LastingEffect::onDamageGiven(Unit* caster, Unit* target, int damage, bool isPhysical) {
    return damage;
}

int LastingEffect::onHealTaken(Unit* caster, Unit* target, int healAmount) {
    return healAmount;
}

float LastingEffect::modifyOutgoingMultiplier(Unit* caster, float mult) const {
    return mult;
}

void LastingEffect::onSuccessfulSkillHit(Unit* caster, Unit* target) {
}
