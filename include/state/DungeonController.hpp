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
#include "util/QuestManager.hpp"
#include <memory>
#include <vector>
#include "unit/character/Fighter.hpp"
#include "unit/character/Character.hpp"
#include "unit/mob/Mob.hpp"
#include "mob/MobLootManager.hpp"
#include "gui/HUD.hpp"
#include "gui/Animation.hpp"
#include "gui/DungeonDecorationsManager.hpp"
#include "gui/InventoryGUI.hpp"

class Vec2iLess
{
public:
    bool operator()(const sf::Vector2i &a,
                    const sf::Vector2i &b) const
    {
        // first by x, then by y
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    }
};

class DungeonController
{
public:
    DungeonController(sf::RenderWindow &window,
                      char startRank,
                      const std::string &tmxFile,
                      Inventory &inv,
                      QuestManager &qM_,
                      std::vector<Unit *> &party_,
                      std::unique_ptr<Character> &partner_,
                      MobLootManager &glbLoot_,
                      sf::Font &font);

    DungeonController(sf::RenderWindow &window,
                      Floor &&fixedFloor,
                      std::vector<ChamberBlueprint> const &blueprint,
                      const std::string &tmxFile,
                      Inventory &inv,
                      QuestManager &qM_,
                      std::vector<Unit *> &party_,
                      std::unique_ptr<Character> &partner_,
                      MobLootManager &glbLoot_,
                      sf::Font &font);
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
    bool exitRequested_ = false;

    // Hero
    // std::vector<std::unique_ptr<Character>> party_;
    std::vector<Unit *> party_;
    Unit *hero_ = nullptr;

    // Mob pool & textures
    sf::Texture mobTex_;
    sf::Texture chestTex_, regenTex_;
    sf::Texture chestOpenTex_;
    sf::Sprite chestOpenSpr_;
    // std::vector<std::unique_ptr<Mob>> mobPool_;
    std::vector<Unit *> mobPool_;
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

    // TORCH
    Animation torchAnim;
    sf::Clock torchClock;
    std::vector<Animation> torches_;

    // Decorations
    std::unique_ptr<DecorationsManager> decorations_;

    sf::Texture horizontalDoorTex_, verticalDoorTex_;
    sf::Sprite horizontalDoorSpr_, verticalDoorSpr_;

    std::map<sf::Vector2i, size_t, Vec2iLess> chamberCombo_;
    size_t nextDeco_ = 0;

    // inventory overlay
    bool showInventory_ = false;
    Inventory &inventory_;
    gui::InventoryGUI inventoryGui_;
    sf::Texture invIconTex_;
    sf::Sprite invIcon_;

    // temp inventory
    std::vector<Item* > temp_;

    // mobloot manager
    MobLootManager &glbLoot;
};
