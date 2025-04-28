// src/gui/DungeonDecorationsManager.cpp
#include "gui/DungeonDecorationsManager.hpp"
#include <stdexcept>

DecorationsManager::DecorationsManager(unsigned chamberCols,
                                       unsigned chamberRows,
                                       float tileW, float tileH)
    : cols_(chamberCols), rows_(chamberRows), tileW_(tileW), tileH_(tileH), rng_(std::random_device{}())
{
}

void DecorationsManager::loadLayouts(
    const std::vector<std::vector<sf::Vector2i>> &layouts,
    const std::vector<std::string> &texturePaths)
{
    if (layouts.size() != texturePaths.size())
        throw std::runtime_error("Layouts/texturePaths size mismatch");

    layouts_.clear();
    textures_.clear();

    for (size_t i = 0; i < layouts.size(); ++i)
    {
        Layout L;
        L.positions = layouts[i];
        L.texturePath = texturePaths[i];
        layouts_.push_back(std::move(L));

        sf::Texture tex;
        if (!tex.loadFromFile(texturePaths[i]))
            throw std::runtime_error("Cannot load decoration texture: " + texturePaths[i]);
        tex.setSmooth(false);
        textures_[texturePaths[i]] = std::move(tex);
    }
}

void DecorationsManager::generateForChamber(int chamberX, int chamberY)
{
    if (layouts_.empty())
        return;

    std::uniform_int_distribution<size_t> dist(0, layouts_.size() - 1);
    size_t idx = dist(rng_);

    currentDecor_.clear();
    for (auto const &pos : layouts_[idx].positions)
    {
        auto const &path = layouts_[idx].texturePath;
        auto const &tex = textures_.at(path);
        Decoration deco(tex, {float(pos.x), float(pos.y)}, tileW_, tileH_);
        currentDecor_.push_back(std::move(deco));
    }
}

void DecorationsManager::draw(sf::RenderTarget &target) const
{
    for (auto const &d : currentDecor_)
        d.draw(target);
}
