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

class DungeonController
{
public:
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile);
    void run();

private:
    // Template TMX room data
    tmx::Map map_;
    unsigned firstGID_;
    sf::Texture floorTex_;
    std::vector<sf::VertexArray> floorLayers_;
    sf::Vector2f tileSize_;
    float mapScaleX_ = 1.f;
    float mapScaleY_ = 1.f;

    // ⭐️ Mob / Chest textures ⭐️
    sf::Texture mobTex_;
    sf::Texture chestTex_;

    // Dynamic dungeon backbone
    Dungeon dungeon_;
    Floor *currentFloor_ = nullptr;

    // Rendering & GUI
    sf::RenderWindow &window_;
    sf::RenderTexture sceneRT_;
    sf::Shader torchShader_;
    HUD hud_;

    // Our party
    std::vector<std::unique_ptr<Fighter>> party_;
    Fighter *hero_ = nullptr;

    // Logic for movement
    sf::Vector2i curChamber_;
    std::vector<std::vector<bool>> visited_;

    // Helpers (unused but kept for consistency)
    void handleInput();
    void updateView(); // no panning here, hero is static
    void renderScene();
    void renderMinimap() {} // stub

    // no copy
    DungeonController(const DungeonController &) = delete;
    DungeonController &operator=(const DungeonController &) = delete;
};
