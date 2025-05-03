#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect takes turn faster
 */
class SpeedUpEffect : public LastingEffect {
private:
    float multiplier; 
public:

    SpeedUpEffect(int duration, float multiplier);
    SpeedUpEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable, float multiplier);
    ~SpeedUpEffect() override;
    std::shared_ptr<Effect> clone() const;
    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
};