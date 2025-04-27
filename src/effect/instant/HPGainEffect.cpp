#include "HPGainEffect.hpp"

HPGainEffect::HPGainEffect(std::string name, std::string description, int percentage, bool isHPBased = false) :
    InstantEffect(name, description, isPhysical), percentage(percentage), isHPBased(isHPBased)
{
}

HPGainEffect::~HPGainEffect() {}

HPGainEffect::apply(Unit* caster, Unit* target) {
    for (auto it = )
}