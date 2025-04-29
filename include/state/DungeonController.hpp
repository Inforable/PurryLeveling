// src/state/DungeonController.hpp
#pragma once

#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include "dungeon/Dungeon.hpp"
#include "dungeon/Floor.hpp"
#include "dungeon/ChamberBlueprint.hpp"
#include "util/DialogueManager.hpp"
#include "util/EventManager.hpp"
#include <memory>
#include <vector>
#include "character/Fighter.hpp"
#include "mob/Mob.hpp"
#include "gui/HUD.hpp"
#include "gui/Animation.hpp"

class DungeonController
{
public:
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile);
                      
    DungeonController(sf::RenderWindow &window,
                    Floor &&fixedFloor,
                    std::vector<ChamberBlueprint> const& blueprint,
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
    unsigned templateCols_ = 0;
    unsigned templateRows_ = 0;

    // Offscreen & shader
    sf::RenderWindow &window_;
    DialogueManager dialogue_;
    EventManager eventManager_;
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
    sf::Texture mobTex_;
    sf::Texture chestTex_, regenTex_;
    std::vector<std::unique_ptr<Mob>> mobPool_;
    size_t nextMobIdx_ = 0;
    size_t currentMobIdx_ = 0;

    // Objects
    sf::Sprite chestSpr_, regenSpr_;

    // Logical movement
    sf::Vector2i curChamber_;
    std::vector<std::vector<bool>> visited_;

    // Layout / scaling
    sf::Vector2f basePos_;
    float step_ = 0.f;

    // Main loops
    void handleInput();
    void renderScene();
    void renderMinimap();
    void drawBackground();

    DungeonController(const DungeonController &) = delete;
    DungeonController &operator=(const DungeonController &) = delete;
};
