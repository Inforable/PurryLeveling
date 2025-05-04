#pragma once

#include "effect/LastingEffect.hpp"
#include <memory>

class StrengthenEffect : public LastingEffect {
private:
    float multiplier; // Example: 0.3f for +30% damage

public:
    StrengthenEffect(std::string name, std::string description, int duration, bool isPhysical, bool isImmutable, float multiplier);
    ~StrengthenEffect() override;
    void apply(Unit* caster, Unit* target);
    void remove(Unit* target);

    std::shared_ptr<Effect> clone() const override;
};
