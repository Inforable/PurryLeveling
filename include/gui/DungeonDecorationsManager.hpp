// src/gui/DungeonDecorationsManager.hpp
#pragma once
#include <vector>
#include <random>
#include <string>
#include <map>
#include <SFML/Graphics.hpp>
#include "DungeonDecoration.hpp"

class DecorationsManager
{
public:
    DecorationsManager(unsigned chamberCols,
                       unsigned chamberRows,
                       float tileW, float tileH);

    // layouts: each is a list of tile‐coords; texturePaths must align 1:1
    void loadLayouts(const std::vector<std::vector<sf::Vector2i>> &layouts,
                     const std::vector<std::string> &texturePaths);

    // call this when entering a new chamber
    void generateForChamber(int chamberX, int chamberY);

    // draw all active decorations
    void draw(sf::RenderTarget &target) const;

private:
    unsigned cols_, rows_;
    float tileW_, tileH_;

    class Layout
    {
    public:
        std::vector<sf::Vector2i> positions;
        std::string texturePath;
    };

    std::vector<Layout> layouts_;
    std::vector<Decoration> currentDecor_;
    std::map<std::string, sf::Texture> textures_;
    std::mt19937 rng_;
};
