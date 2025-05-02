#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit affected will have its turn count decreased
 */
class BashEffect : public Effect {
private:
    int turnCountDamage; 
public:
    BashEffect(std::string name, std::string description, int turnCountDamage = 10, bool isPhysical = true, bool isBuff = false);
    ~BashEffect();
    std::shared_ptr<Effect> clone() const override;
    void apply(Unit* caster, Unit* target) override;
};