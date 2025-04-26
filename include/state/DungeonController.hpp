#pragma once

#include <SFML/Graphics.hpp>
#include "dungeon/Dungeon.hpp"
#include "dungeon/Floor.hpp"
#include <memory>
#include <vector>
#include "character/Character.hpp"
#include "gui/HUD.hpp"
#include "gui/Animation.hpp"

class DungeonController
{
public:
    // new ctor takes a TMX path
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile);
    void run();

private:
    // Dynamic backend
    Dungeon dungeon_;
    Floor *currentFloor_;

    // Rendering & GUI
    sf::RenderWindow &window_;
    sf::View camera_;
    sf::RenderTexture sceneRT_;
    sf::Shader torchShader_;
    HUD hud_;

    // Party
    std::vector<std::unique_ptr<Character>> party_;
    Character *hero_; // direct pointer to first party member

    // Movement & map tracking
    sf::Vector2i curChamber_;
    int mapCols_, mapRows_;

    // Position mapping for sprite
    sf::Vector2f basePos_; // screen center corresponds to chamber (0,0)
    float step_;           // pixels per chamber

    // Map file path (static TMX, for fallback)
    std::string mapFile_;

    // Input/output tracking
    std::vector<std::vector<bool>> visited_;

    // Lifecycle
    void loadAssets(char rank);
    void handleInput();
    void updateView();
    void renderScene();
    void renderMinimap();
};
