#include "effect/lasting/BlockBoostEffect.hpp"

BlockBoostEffect::BlockBoostEffect(std::string name, std::string description, int duration, bool isImmutable, float bonusChance)
    : LastingEffect(name, description, EffectTag::BLOCK_BOOST, duration, true, true, isImmutable), bonusChance(bonusChance) {}

BlockBoostEffect::~BlockBoostEffect() {}

std::shared_ptr<Effect> BlockBoostEffect::clone() const {
    return std::make_shared<BlockBoostEffect>(*this);
}

float BlockBoostEffect::getBonusChance() const {
    return bonusChance;
}
