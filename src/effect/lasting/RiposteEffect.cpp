#include "effect/lasting/RiposteEffect.hpp"
#include "effect/lasting/SlowEffect.hpp"

RiposteEffect::RiposteEffect(std::string name, std::string description, int duration)
    : LastingEffect(name, description, EffectTag::SLOW, duration, true, true, true) {}

RiposteEffect::~RiposteEffect() {}

std::shared_ptr<Effect> RiposteEffect::clone() const {
    return std::make_shared<RiposteEffect>(*this);
}

int RiposteEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    auto slow = std::make_shared<SlowEffect>("Riposte Slow", "Slowed for hitting a fighter", 1, false, 0.5f);
    slow->apply(target, caster); // target = attacker
    return damage;
}