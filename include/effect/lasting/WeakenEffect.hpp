#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect has their STR and INT reduced
 */
class WeakenEffect : public LastingEffect {
private:
    float multiplier; 
public:
    WeakenEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier);
    ~WeakenEffect() override;
    std::shared_ptr<Effect> clone() const;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
};