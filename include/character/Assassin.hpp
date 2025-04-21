#pragma once
#include "Character.hpp"

class Assassin : Character {
  Assassin(const std::string& name);
  void levelUp() override;
};