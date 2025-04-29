// src/gui/DungeonDecoration.hpp
#pragma once
#include <SFML/Graphics.hpp>

class Decoration
{
public:
    Decoration(const sf::Texture &tex,
               const sf::Vector2f &tilePos,
               float tileW, float tileH)
    {
        sprite_.setTexture(tex);
        sprite_.setPosition(tilePos.x * tileW,
                            tilePos.y * tileH);
    }

    void draw(sf::RenderTarget &target) const
    {
        target.draw(sprite_);
    }

private:
    sf::Sprite sprite_;
};
