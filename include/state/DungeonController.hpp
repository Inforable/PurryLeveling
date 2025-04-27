#pragma once

#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include "dungeon/Dungeon.hpp"
#include "dungeon/Floor.hpp"
#include <memory>
#include <vector>
#include "character/Fighter.hpp"
#include "gui/HUD.hpp"
#include "gui/Animation.hpp"

class DungeonController
{
public:
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile);
    void run();

private:
    // TMX map data
    tmx::Map map_;
    unsigned floorFirstGID_, objectFirstGID_;
    sf::Texture floorTex_, objectTex_;
    sf::Vector2f tileSize_;
    unsigned floorCols_, objectCols_;
    std::vector<sf ::VertexArray> floorLayers_, objectLayers_;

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
    std::vector<std::unique_ptr<Unit>> party_;
    Unit *hero_;

    // Movement & map tracking
    sf::Vector2i curChamber_;
    int mapCols_, mapRows_;

    // Position mapping for sprite
    sf::Vector2f basePos_;
    float step_;

    // Static TMX path
    std::string mapFile_;

    // Input tracking
    std::vector<std::vector<bool>> visited_;

    // Internal
    void loadAssets(char rank);
    void handleInput();
    void updateView();
    void renderScene();
    void renderMinimap();
};
