#pragma once
#include "Character.hpp"

class Fighter : Character {
  Fighter(const std::string& name);
  void levelUp() override;
};