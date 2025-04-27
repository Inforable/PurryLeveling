#pragma once
#include <SFML/Graphics.hpp>
#include "dungeon/Chamber.hpp"

class DynamicMapRenderer
{
public:
    DynamicMapRenderer() = default;

    // must call once after you know your tileSize
    void init(const sf::Vector2f &tileSize);

    // draw objects for this chamber
    void drawOverlay(sf::RenderTarget &rt,
                     Chamber *c,
                     const sf::Vector2i &coord);

private:
    sf::Texture mobTex_, chestTex_, torchTex_;
    sf::Vector2f tileSize_;
};