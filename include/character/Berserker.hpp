#pragma once
#include "Character.hpp"

class Berserker : Character {
  Berserker(const std::string& name);
  void levelUp() override;
};