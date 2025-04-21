#pragma once
#include "Character.hpp"

class Necromancer : public Character {
public:
  Necromancer(const std::string& name);
  void levelUp() override;
};