#pragma once

#include "effect/LastingEffect.hpp"

class BlockBoostEffect : public LastingEffect {
private:
    float bonusChance;

public:
    BlockBoostEffect(std::string name, std::string description, int duration, bool isImmutable, float bonusChance);
    ~BlockBoostEffect() override;

    std::shared_ptr<Effect> clone() const override;

    float getBonusChance() const;
};