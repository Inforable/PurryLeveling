#include "skill/Effect.hpp"

Effect::Effect(std::string name, std::string description, int duration)
  : name(name), description(description), duration(duration), remainingDuration(duration) {}

Effect::~Effect() {}

std::string Effect::getName() const {
  return name;
}

std::string Effect::getDescription() const {
  return description;
}

int Effect::getDuration() const {
  return duration;
}

int Effect::getRemainingDuration() const {
  return remainingDuration;
}

void Effect::decrementDuration() {
  if (remainingDuration > 0) --remainingDuration;
}

bool Effect::isExpired() const {
  return remainingDuration <= 0;
}