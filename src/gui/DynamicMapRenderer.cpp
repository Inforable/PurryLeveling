#include "gui/DynamicMapRenderer.hpp"
#include <stdexcept>

void DynamicMapRenderer::init(const sf::Vector2f &tileSize)
{
    tileSize_ = tileSize;
    if (!mobTex_.loadFromFile("assets/images/unit/mob/mob.png"))
        throw std::runtime_error("DynamicMapRenderer: missing mob.png");
    if (!chestTex_.loadFromFile("assets/images/objects/chest.png"))
        throw std::runtime_error("DynamicMapRenderer: missing chest.png");
    mobTex_.setSmooth(false);
    chestTex_.setSmooth(false);
}

void DynamicMapRenderer::drawOverlay(sf::RenderTarget &rt,
                                     Chamber *c,
                                     const sf::Vector2i &coord)
{
    if (!c)
        return;

    // top-left of this chamber in map‐space
    sf::Vector2f origin(float(coord.x) * tileSize_.x,
                        float(coord.y) * tileSize_.y);

    sf::Sprite spr;
    switch (c->getType())
    {
    case 'M':
        spr.setTexture(mobTex_);
        // place at ¾ across tile horizontally, centered vertically
        spr.setOrigin(mobTex_.getSize().x / 2.f,
                      mobTex_.getSize().y / 2.f);
        spr.setPosition(origin + sf::Vector2f(tileSize_.x * 0.75f,
                                              tileSize_.y * 0.5f));
        rt.draw(spr);
        break;

    case 'C':
        spr.setTexture(chestTex_);
        // place at ¼ across tile horizontally, centered vertically
        spr.setOrigin(chestTex_.getSize().x / 2.f,
                      chestTex_.getSize().y / 2.f);
        spr.setPosition(origin + sf::Vector2f(tileSize_.x * 0.25f,
                                              tileSize_.y * 0.5f));
        rt.draw(spr);
        break;

    default:
        break;
    }
}
