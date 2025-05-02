#pragma once

#include "effect/LastingEffect.hpp"

class TauntEffect : public LastingEffect {
public:
    TauntEffect(std::string name, std::string description, int duration, bool isImmutable);
    ~TauntEffect() override;

    std::shared_ptr<Effect> clone() const override;
};