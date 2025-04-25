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
    Dungeon dungeon_;
    Floor *currentFloor_;
    sf::RenderWindow &window_;
    sf::View camera_;
    sf::RenderTexture sceneRT_;
    sf::Shader torchShader_;
    std::vector<std::unique_ptr<Character>> party_;
    HUD hud_;
    int mapCols_, mapRows_;
    std::vector<std::vector<bool>> visited_;
    sf::Vector2i curChamber_;
    std::string mapFile_;

    void loadAssets(char rank);
    void handleInput();
    void updateView();
    void renderScene();
    void renderMinimap();
};