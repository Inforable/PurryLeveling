#pragma once
#include <SFML/Graphics.hpp>
#include "unit/Unit.hpp"

class HUD
{
public:
  enum class Mode { Dungeon, Battle };

  HUD(Mode m, sf::Font& font_);
  void setUnit(const Unit* u) { unit_ = u; }
  void update();  
  void draw(sf::RenderWindow& rw);

private:
  Mode           mode_;
  const Unit*    unit_ = nullptr;
  sf::Font&       font_;
  sf::Text       nameTxt_, lvlTxt_, hpTxt_, manaTxt_;
};