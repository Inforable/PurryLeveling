#pragma once
#include <SFML/Graphics.hpp>
#include "dungeon/Chamber.hpp"

/// Draws a 16×16-px mob or chest sprite next to your hero,
/// based on the current Chamber’s type.
class DynamicMapRenderer
{
public:
    /// Must be called once, after you've computed your template’s tileSize.
    void init(const sf::Vector2f &tileSize);

    /// Draws a mob (’M’) or chest (’C’) inside the tile at coord,
    /// just offset a bit so it sits beside the center hero.
    void drawOverlay(sf::RenderTarget &rt,
                     Chamber *c,
                     const sf::Vector2i &coord);

private:
    sf::Vector2f tileSize_;
    sf::Texture mobTex_;
    sf::Texture chestTex_;
};
