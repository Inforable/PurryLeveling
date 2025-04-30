#pragma once

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect cannot be purified if cantPurify(), or cannot be dispersed if cantDisperse()
 */
class FatedEffect : public LastingEffect {
public:
    FatedEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable);
    ~FatedEffect() override;
    std::shared_ptr<Effect> clone() const;
    bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) override;
};