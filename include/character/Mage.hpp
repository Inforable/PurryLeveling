#pragma once
#include "Character.hpp"

class Mage : public Character {
public:
  Mage(const std::string& name);
  void levelUp() override;
};