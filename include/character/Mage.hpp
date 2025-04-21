#pragma once
#include "Character.hpp"

class Mage : Character {
  Mage(const std::string& name);
  void levelUp() override;
};