#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "unit/character/Character.hpp"

class CharacterChoiceGUI
{
public:
    CharacterChoiceGUI(sf::RenderWindow &window, const std::string &backgroundImage);
    std::unique_ptr<Character> run();

private:
    sf::RenderWindow &window_;
    std::string backgroundImage_;
    sf::Texture backgroundTex_;
    sf::Sprite backgroundSprite_;
    sf::Font font_;
    std::vector<std::unique_ptr<Character>> candidates_;
    std::vector<sf::Text> labels_;
    int selectedIndex_;

    void createCandidates();
    void updateLayout();
};
