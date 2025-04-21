#pragma once
#include "Character.hpp"

class Fighter : public Character {
public:
  Fighter(const std::string& name);
  void levelUp() override;
};