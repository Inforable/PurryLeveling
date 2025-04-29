// include/gui/AnimatedDecoration.hpp
#pragma once
#include "gui/Animation.hpp"

class AnimatedDecoration
{
public:
    Animation anim;
    AnimatedDecoration(const std::string &folder,
                       const std::string &baseName,
                       unsigned frames,
                       float fps,
                       const sf::Vector2f &tilePos,
                       float tileW, float tileH)
    {
        anim.fps = fps;
        anim.loadFromFiles(folder, baseName, frames);
        anim.setPosition(tilePos.x * tileW, tilePos.y * tileH);
    }
    void update(float dt) { anim.update(dt); }
    void draw(sf::RenderTarget &rt) { anim.draw(rt); }
};