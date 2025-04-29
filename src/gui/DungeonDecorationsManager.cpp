// src/gui/DungeonDecorationsManager.cpp
#include "gui/DungeonDecorationsManager.hpp"
#include <stdexcept>
#include <array>

DecorationsManager::DecorationsManager(unsigned c, unsigned r, float w, float h)
    : cols_(c), rows_(r), tileW_(w), tileH_(h), rng_(std::random_device{}())
{
}

void DecorationsManager::loadLayouts(
    const std::vector<std::vector<sf::Vector2i>> &layouts,
    const std::vector<std::string> &names)
{
    if (layouts.size() != names.size())
        throw std::runtime_error("Layouts/names size mismatch");
    layouts_.clear();
    for (size_t i = 0; i < layouts.size(); ++i)
        layouts_.push_back({layouts[i], names[i]});
}

void DecorationsManager::generateForChamber(int cx, int cy)
{
    if (layouts_.empty())
        return;
    std::uniform_int_distribution<size_t> dist(0, combos_.size() - 1);
    generateForChamber(cx, cy, dist(rng_));
}

void DecorationsManager::generateForChamber(int cx, int cy, size_t comboIdx)
{
    if (layouts_.empty())
        return;
    comboIdx %= combos_.size();
    activeDecos_.clear();

    for (auto li : combos_[comboIdx])
    {
        auto &L = layouts_[li];
        for (auto &p : L.pos)
        {
            activeDecos_.emplace_back(
                "assets/images/objects/" + L.name,
                L.name + "_",
                4, 4.f,
                sf::Vector2f(static_cast<float>(p.x),
                             static_cast<float>(p.y)),
                tileW_, tileH_);
        }
    }
}

void DecorationsManager::update(float dt)
{
    for (auto &d : activeDecos_)
        d.update(dt);
}

void DecorationsManager::draw(sf::RenderTarget &rt)
{
    for (auto &d : activeDecos_)
        d.draw(rt);
}
