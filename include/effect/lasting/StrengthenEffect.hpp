#pragma once

#include "effect/LastingEffect.hpp"
#include <memory>

class StrengthenEffect : public LastingEffect {
private:
    float multiplier; // Example: 1.3f for +30% damage

public:
    StrengthenEffect(std::string name, std::string description, int duration, bool isPhysical, bool isImmutable, float multiplier);
    ~StrengthenEffect() override;

    std::shared_ptr<Effect> clone() const override;

/**
     * @brief Modify the outgoing damage multiplier caused by the unit
     * 
     * @param caster The attacker
     * @param target The recipient of the damage
     * @param baseMultiplier Multiplier before modification
     * @return Modified multiplier
     */
    virtual float modifyOutgoingMultiplier(Unit* caster, float baseMultiplier) const;
};
