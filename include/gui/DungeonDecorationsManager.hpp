#pragma once
#include <vector>
#include <string>
#include <random>
#include <array>
#include <SFML/Graphics.hpp>
#include "gui/AnimatedDecoration.hpp"

class DecorationsManager
{
public:
    DecorationsManager(unsigned cols, unsigned rows,
                       float tileW, float tileH);

    void loadLayouts(const std::vector<std::vector<sf::Vector2i>> &layouts,
                     const std::vector<std::string> &objectNames);

    void generateForChamber(int cx, int cy);
    void generateForChamber(int cx, int cy, size_t comboIdx);

    void update(float dt);
    void draw(sf::RenderTarget &rt);

    // **new**: how many decoration‐combos there are
    static constexpr size_t getComboCount() { return combos_.size(); }

private:
    static constexpr std::array<std::array<size_t, 2>, 4> combos_ =
        {{{{0, 3}}, {{0, 2}}, {{1, 3}}, {{1, 2}}}};
    unsigned cols_, rows_;
    float tileW_, tileH_;
    std::mt19937 rng_;

    class Layout
    {
    public:
        std::vector<sf::Vector2i> pos;
        std::string name;
    };
    std::vector<Layout> layouts_;
    std::vector<AnimatedDecoration> activeDecos_;
};
