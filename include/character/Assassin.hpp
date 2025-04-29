#pragma once
#include "Character.hpp"

class Assassin : public Character {
public:
  Assassin(const std::string& name);
  void levelUp() override;
};