#include "gui/DynamicMapRenderer.hpp"
#include <stdexcept>

void DynamicMapRenderer::init(const sf::Vector2f &tileSize)
{
    tileSize_ = tileSize;
    if (!mobTex_.loadFromFile("assets/images/unit/mob/mob.png"))
        throw std::runtime_error("Missing mob.png");
    if (!chestTex_.loadFromFile("assets/images/objects/chest.png"))
        throw std::runtime_error("Missing chest.png");
    mobTex_.setSmooth(false);
    chestTex_.setSmooth(false);
}

void DynamicMapRenderer::drawOverlay(sf::RenderTarget &rt,
                                     Chamber *c,
                                     const sf::Vector2i &coord)
{
    if (!c)
        return;
    sf::Sprite spr;
    auto origin = sf::Vector2f(coord.x * tileSize_.x,
                               coord.y * tileSize_.y);

    switch (c->getType())
    {
    case 'M':
        spr.setTexture(mobTex_);
        spr.setOrigin(mobTex_.getSize().x / 2.f,
                      mobTex_.getSize().y / 2.f);
        spr.setPosition(origin + tileSize_ * 0.5f);
        rt.draw(spr);
        break;
    case 'C':
        spr.setTexture(chestTex_);
        spr.setOrigin(chestTex_.getSize().x / 2.f,
                      chestTex_.getSize().y / 2.f);
        spr.setPosition(origin + sf::Vector2f(tileSize_.x * 0.5f,
                                              tileSize_.y * 0.75f));
        rt.draw(spr);
        break;
    case 'T':
        spr.setTexture(torchTex_);
        spr.setOrigin(torchTex_.getSize().x / 2.f,
                      torchTex_.getSize().y / 2.f);
        for (int dx = 0; dx < 2; ++dx)
            for (int dy = 0; dy < 2; ++dy)
            {
                spr.setPosition(origin +
                                sf::Vector2f(dx * tileSize_.x, dy * tileSize_.y));
                rt.draw(spr);
            }
        break;
    default:
        break;
    }
}