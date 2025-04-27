// src/state/DungeonController.hpp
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
#include "mob/Mob.hpp" // ↪ for the Mob pool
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
    // TMX template room
    tmx::Map map_;
    unsigned firstGID_;
    sf::Texture floorTex_;
    std::vector<sf::VertexArray> floorLayers_;
    sf::Vector2f tileSize_;
    float mapScaleX_ = 1.f;
    float mapScaleY_ = 1.f;
    unsigned templateCols_ = 0; // ↪ newly added
    unsigned templateRows_ = 0; // ↪ newly added

    // Offscreen & shader
    sf::RenderWindow &window_;
    sf::RenderTexture sceneRT_;
    sf::Shader torchShader_;
    HUD hud_;

    // Dynamic dungeon backend
    Dungeon dungeon_;
    Floor *currentFloor_ = nullptr;

    // Hero
    std::vector<std::unique_ptr<Fighter>> party_;
    Fighter *hero_ = nullptr;

    // Mob pool & textures
    sf::Texture mobTex_;                        // ↪ newly added
    sf::Texture chestTex_;                      // ↪ newly added
    std::vector<std::unique_ptr<Mob>> mobPool_; // ↪ newly added
    size_t nextMobIdx_ = 0;                     // ↪ newly added
    size_t currentMobIdx_ = 0;                  // ↪ newly added

    // Logical movement
    sf::Vector2i curChamber_;
    std::vector<std::vector<bool>> visited_;

    // Layout / scaling
    sf::Vector2f basePos_;
    float step_ = 0.f; // ↪ already declared, just keep

    // Main loops
    void handleInput();
    void renderScene();
    void renderMinimap();

    DungeonController(const DungeonController &) = delete;
    DungeonController &operator=(const DungeonController &) = delete;
};
