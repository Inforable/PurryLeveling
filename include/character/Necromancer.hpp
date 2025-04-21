#pragma once
#include "Character.hpp"

class Necromancer : Character {
  Necromancer(const std::string& name);
  void levelUp() override;
};