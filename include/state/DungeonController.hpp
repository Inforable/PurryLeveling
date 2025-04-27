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
    // Construct with render window, starting rank, and template TMX file
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile);
    void run();

private:
    // TMX map data (template room)
    tmx::Map map_;
    unsigned firstGID_;
    sf::Texture floorTex_;
    std::vector<sf::VertexArray> floorLayers_;
    sf::Vector2f tileSize_;
    float mapScaleX_ = 1.f;
    float mapScaleY_ = 1.f;

    // Dynamic backend
    Dungeon dungeon_;
    Floor *currentFloor_ = nullptr;

    // Rendering & GUI
    sf::RenderWindow &window_;
    sf::View camera_;
    sf::RenderTexture sceneRT_;
    sf::Shader torchShader_;
    HUD hud_;

    // Party and main hero character
    std::vector<std::unique_ptr<Fighter>> party_;
    Fighter *hero_ = nullptr;

    // Logical dungeon movement
    sf::Vector2i curChamber_;
    sf::Vector2f basePos_;
    float step_ = 0.f;
    std::vector<std::vector<bool>> visited_;

    // Static TMX path
    std::string mapFile_;

    // Main loops
    void handleInput();
    void updateView();
    void renderScene();
    void renderMinimap();

    // Disable copying
    DungeonController(const DungeonController &) = delete;
    DungeonController &operator=(const DungeonController &) = delete;
};
