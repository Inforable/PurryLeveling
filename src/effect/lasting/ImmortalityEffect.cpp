#include "effect/lasting/ImmortalityEffect.hpp"
#include <iostream>

ImmortalityEffect::ImmortalityEffect(std::string name, std::string description, int duration, bool isImmutable) 
: LastingEffect(name, description, EffectTag::IMMORTALITY, duration, true, true, isImmutable)
{

}

std::shared_ptr<Effect> ImmortalityEffect::clone() const {
    return std::make_shared<ImmortalityEffect>(*this);
}

ImmortalityEffect::~ImmortalityEffect() {
}

int ImmortalityEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    std::cout << "DEBUG IMMORTALITY" << std::endl;
    return 0;
}
