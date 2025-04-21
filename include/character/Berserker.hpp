#pragma once
#include "Character.hpp"

class Berserker : public Character {
public:
  Berserker(const std::string& name);
  void levelUp() override;
};