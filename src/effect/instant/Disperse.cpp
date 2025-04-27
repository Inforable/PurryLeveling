#include "Disperse.hpp"
#include "unit/Unit.hpp"

Disperse::Disperse(std::string name, std::string description, bool isPhysical, bool isPurify) : 
    Effect(name, description, isPhysical), isPurify(isPurify) {
}

Disperse::~Disperse() {
}

void Disperse::apply(Unit* caster, Unit* target) {
    // Apply the disperse effect to the target unit
    if (target->onEffectTaken(target, this)) {
        target->onDisperseEffect(isPurify)
    }
    return;
    // Disperse the target unit's effects
}