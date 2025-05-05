// src/state/DungeonController.cpp
#include "state/DungeonController.hpp"
#include "dungeon/ChamberBlueprint.hpp"
#include "unit/character/Fighter.hpp"
#include "unit/mob/Mob.hpp"
#include "unit/mob/GhoulMob.hpp"
#include "unit/mob/SkeletonMob.hpp"
#include "unit/mob/SpiritMob.hpp"
#include "unit/mob/UndeadMob.hpp"
#include "assets/Assets.hpp"
#include "util/DialogueManager.hpp"
#include "util/QuestManager.hpp"
#include "battle/BattleManager.hpp"
#include "battle/CLIObserver.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

DungeonController::DungeonController(sf::RenderWindow &window,
                                     char startRank,
                                     const std::string &tmxFile,
                                     Inventory &inv,
                                     QuestManager &qM_,
                                     std::vector<Unit *> &party_,
                                     std::unique_ptr<Character> &partner_,
                                     MobLootManager &glbLoot_,
                                     sf::Font &font)
    : window_(window),
      dungeon_(startRank),
      dialogue_(font),
      eventManager_(&dialogue_, &qM_, party_, partner_),
      hud_(HUD::Mode::Dungeon, font),
      party_(party_),
      inventory_(inv),
      inventoryGui_(font),
      glbLoot(glbLoot_)
{
    std::srand(unsigned(std::time(nullptr)));

    //
    // 1) Load & bake the 21×15 template room
    //
    if (!map_.load(tmxFile))
        throw std::runtime_error("Failed to load template: " + tmxFile);
    auto const &tileset = map_.getTilesets().front();

    if (!floorTex_.loadFromFile(tileset.getImagePath()))
        throw std::runtime_error("Failed to load tileset image");
    floorTex_.setSmooth(false);

    firstGID_ = tileset.getFirstGID();
    auto tsz = map_.getTileSize();
    tileSize_ = {float(tsz.x), float(tsz.y)};

    // bake only the first tile‐layer into a VA
    for (auto &layerPtr : map_.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;
        auto const &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        templateCols_ = dims.x;
        templateRows_ = dims.y;
        auto const &tiles = TL.getTiles();

        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
        unsigned cols = floorTex_.getSize().x / tsz.x;

        for (unsigned y = 0; y < dims.y; ++y)
        {
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (!gid)
                    continue;

                unsigned local = gid - firstGID_;
                float tx = (local % cols) * tileSize_.x;
                float ty = (local / cols) * tileSize_.y;
                int v = int(i) * 4;

                va[v + 0].position = {x * tileSize_.x, y * tileSize_.y};
                va[v + 1].position = {(x + 1) * tileSize_.x, y * tileSize_.y};
                va[v + 2].position = {(x + 1) * tileSize_.x, (y + 1) * tileSize_.y};
                va[v + 3].position = {x * tileSize_.x, (y + 1) * tileSize_.y};

                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize_.x, ty};
                va[v + 2].texCoords = {tx + tileSize_.x, ty + tileSize_.y};
                va[v + 3].texCoords = {tx, ty + tileSize_.y};
            }
        }

        floorLayers_.push_back(std::move(va));
        break;
    }

    //
    // 2) Compute map→window scale & allocate RT
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * tileSize_.x;
    float mapPxH = float(templateRows_) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 3) Load TEXTURES
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f,
                        chestTex_.getSize().y / 2.f);

    // load open‐chest
    if (!chestOpenTex_.loadFromFile(Assets::getChestOpenPath()))
        throw runtime_error("Missing " + Assets::getChestOpenPath());
    chestOpenTex_.setSmooth(false);
    chestOpenSpr_.setTexture(chestOpenTex_);
    chestOpenSpr_.setOrigin(chestOpenTex_.getSize().x / 2.f,
                            chestOpenTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing " + Assets::getRegenPath());
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f, regenTex_.getSize().y / 2.f);

    // load horizontal door
    if (!horizontalDoorTex_.loadFromFile("assets/images/objects/horizontal_door.png"))
        throw std::runtime_error("Missing horizontal_door.png");
    horizontalDoorTex_.setSmooth(false);
    horizontalDoorSpr_.setTexture(horizontalDoorTex_);
    horizontalDoorSpr_.setOrigin(
        horizontalDoorTex_.getSize().x / 2.f,
        horizontalDoorTex_.getSize().y / 2.f);

    // load vertical door
    if (!verticalDoorTex_.loadFromFile("assets/images/objects/vertical_door.png"))
        throw std::runtime_error("Missing vertical_door.png");
    verticalDoorTex_.setSmooth(false);
    verticalDoorSpr_.setTexture(verticalDoorTex_);
    verticalDoorSpr_.setOrigin(
        verticalDoorTex_.getSize().x / 2.f,
        verticalDoorTex_.getSize().y / 2.f);

    //
    // 4) Torch shader (radius + falloff supplied, texture bound once)
    //
    if (!torchShader_.loadFromFile(Assets::getTorchFrag(), sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 400.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build dynamic backend & initial chamber
    //
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    // 5) Decorator setup, in DungeonController::DungeonController
    decorations_ = std::make_unique<DecorationsManager>(
        templateCols_, templateRows_,
        tileSize_.x, tileSize_.y);

    // Here is where you *specify* the four layouts and their texture keys:
    decorations_->loadLayouts({
                                  {{9, 5}, {11, 5}}, // layout #0: tile coords for “torch”
                                  {{9, 5}, {11, 5}}, // layout #1: tile coords for “flag”
                                  {{12, 8}},         // layout #2: tile coords for “keys”
                                  {{12, 8}, {8, 8}}  // layout #3: tile coords for “peaks”
                              },
                              {"torch", "flag", "keys", "peaks"});

    // Now build chamberCombo_ to pick one of those 0..3 for each chamber...
    std::vector<sf::Vector2i> coords;
    for (int y = 0; y < currentFloor_->getHeight(); ++y)
        for (int x = 0; x < currentFloor_->getWidth(); ++x)
            if (currentFloor_->getChamber(x, y))
                coords.emplace_back(x, y);

    size_t C = decorations_->getComboCount(); // ==4
    for (size_t i = 0; i < coords.size(); ++i)
        chamberCombo_[coords[i]] = i % C;

    // Finally generate the start‐room’s deco:
    decorations_->generateForChamber(
        curChamber_.x,
        curChamber_.y,
        chamberCombo_[curChamber_]);

    //
    // 6) Create hero & place off-center (room for mob/chest)
    //
    hero_ = party_.front();
    hero_->setIdleScale(0.9f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    //
    // 7) Instantiate mobPool_ by counting 'M'-chambers
    //
    int mobCount = currentFloor_->getMobChamberCount();
    std::vector<std::string> types = {"GhoulMob", "SkeletonMob", "UndeadMob", "SpiritMob"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        const std::string &nm = types[i % types.size()];
        std::unique_ptr<Mob> m;

        if (nm == "GhoulMob")
            m = std::make_unique<GhoulMob>(nm, 1, 0);
        else if (nm == "SkeletonMob")
            m = std::make_unique<SkeletonMob>(nm, 1, 0);
        else if (nm == "SpiritMob")
            m = std::make_unique<SpiritMob>(nm, 1, 0);
        else if (nm == "UndeadMob")
            m = std::make_unique<UndeadMob>(nm, 1, 0);
        else
            continue;

        m->initIdleFromFiles(
            Assets::getMobIdleFolder(nm),
            Assets::getMobIdleBase(nm),
            /*count=*/4, /*fps=*/6.f, /*size=*/75.f);

        // Scale mob to match hero height
        auto hb = hero_->getIdleSprite().getLocalBounds();
        auto mb = m->getIdleSprite().getLocalBounds();
        float scale = hb.height / mb.height;
        m->setIdleScale(scale);
        mobPool_.push_back(m.release());
    }

    //
    // 8) Load dialogue JSON
    //
    dialogue_.layout(window_);
    dialogue_.setPlayerName(hero_->getName());
    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");

    // load little bag icon for toggling inventory
    if (!invIconTex_.loadFromFile("assets/images/ui/inventory-icon.png"))
        throw std::runtime_error("Missing inventory icon");
    invIcon_.setTexture(invIconTex_);
    invIcon_.setPosition(10.f, 10.f);

    step_ = tileSize_.x; // unused
}

DungeonController::DungeonController(sf::RenderWindow &window,
                                     Floor &&fixedFloor,
                                     std::vector<ChamberBlueprint> const &blueprint,
                                     const std::string &tmxFile,
                                     Inventory &inv,
                                     QuestManager &qM_,
                                     std::vector<Unit *> &party_,
                                     std::unique_ptr<Character> &partner_,
                                     MobLootManager &glbLoot_,
                                     sf::Font &font)
    : window_(window),
      dungeon_(),
      dialogue_(font),
      eventManager_(&dialogue_, &qM_, party_, partner_),
      hud_(HUD::Mode::Dungeon, font),
      party_(party_),
      inventory_(inv),
      inventoryGui_(font),
      glbLoot(glbLoot_)
{
    std::srand(unsigned(std::time(nullptr)));

    //
    // 1) Load & bake the 21×15 template room
    //
    if (!map_.load(tmxFile))
        throw std::runtime_error("Failed to load template: " + tmxFile);
    auto const &tileset = map_.getTilesets().front();

    if (!floorTex_.loadFromFile(tileset.getImagePath()))
        throw std::runtime_error("Failed to load tileset image");
    floorTex_.setSmooth(false);

    firstGID_ = tileset.getFirstGID();
    auto tsz = map_.getTileSize();
    tileSize_ = {float(tsz.x), float(tsz.y)};

    // bake only the first tile‐layer into a VA
    for (auto &layerPtr : map_.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;
        auto const &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        templateCols_ = dims.x;
        templateRows_ = dims.y;
        auto const &tiles = TL.getTiles();

        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
        unsigned cols = floorTex_.getSize().x / tsz.x;

        for (unsigned y = 0; y < dims.y; ++y)
        {
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (!gid)
                    continue;

                unsigned local = gid - firstGID_;
                float tx = (local % cols) * tileSize_.x;
                float ty = (local / cols) * tileSize_.y;
                int v = int(i) * 4;

                va[v + 0].position = {x * tileSize_.x, y * tileSize_.y};
                va[v + 1].position = {(x + 1) * tileSize_.x, y * tileSize_.y};
                va[v + 2].position = {(x + 1) * tileSize_.x, (y + 1) * tileSize_.y};
                va[v + 3].position = {x * tileSize_.x, (y + 1) * tileSize_.y};

                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize_.x, ty};
                va[v + 2].texCoords = {tx + tileSize_.x, ty + tileSize_.y};
                va[v + 3].texCoords = {tx, ty + tileSize_.y};
            }
        }

        floorLayers_.push_back(std::move(va));
        break;
    }

    //
    // 2) Compute map→window scale & allocate RT
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * tileSize_.x;
    float mapPxH = float(templateRows_) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 3) Load TEXTURES
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f,
                        chestTex_.getSize().y / 2.f);

    // load open‐chest
    if (!chestOpenTex_.loadFromFile(Assets::getChestOpenPath()))
        throw runtime_error("Missing " + Assets::getChestOpenPath());
    chestOpenTex_.setSmooth(false);
    chestOpenSpr_.setTexture(chestOpenTex_);
    chestOpenSpr_.setOrigin(chestOpenTex_.getSize().x / 2.f,
                            chestOpenTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing " + Assets::getRegenPath());
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f, regenTex_.getSize().y / 2.f);

    // load horizontal door
    if (!horizontalDoorTex_.loadFromFile("assets/images/objects/horizontal_door.png"))
        throw std::runtime_error("Missing horizontal_door.png");
    horizontalDoorTex_.setSmooth(false);
    horizontalDoorSpr_.setTexture(horizontalDoorTex_);
    horizontalDoorSpr_.setOrigin(
        horizontalDoorTex_.getSize().x / 2.f,
        horizontalDoorTex_.getSize().y / 2.f);

    // load vertical door
    if (!verticalDoorTex_.loadFromFile("assets/images/objects/vertical_door.png"))
        throw std::runtime_error("Missing vertical_door.png");
    verticalDoorTex_.setSmooth(false);
    verticalDoorSpr_.setTexture(verticalDoorTex_);
    verticalDoorSpr_.setOrigin(
        verticalDoorTex_.getSize().x / 2.f,
        verticalDoorTex_.getSize().y / 2.f);

    //
    // 4) Torch shader (radius + falloff supplied, texture bound once)
    //
    if (!torchShader_.loadFromFile(Assets::getTorchFrag(), sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 400.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build dynamic backend & initial chamber
    //
    fixedFloor.printFloor();
    currentFloor_ = &fixedFloor;
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    // 5) Decorator setup, in DungeonController::DungeonController
    decorations_ = std::make_unique<DecorationsManager>(
        templateCols_, templateRows_,
        tileSize_.x, tileSize_.y);

    // Here is where you *specify* the four layouts and their texture keys:
    decorations_->loadLayouts({
                                  {{9, 5}, {11, 5}}, // layout #0: tile coords for “torch”
                                  {{9, 5}, {11, 5}}, // layout #1: tile coords for “flag”
                                  {{12, 8}},         // layout #2: tile coords for “keys”
                                  {{12, 8}, {8, 8}}  // layout #3: tile coords for “peaks”
                              },
                              {"torch", "flag", "keys", "peaks"});

    // Now build chamberCombo_ to pick one of those 0..3 for each chamber...
    std::vector<sf::Vector2i> coords;
    for (int y = 0; y < currentFloor_->getHeight(); ++y)
        for (int x = 0; x < currentFloor_->getWidth(); ++x)
            if (currentFloor_->getChamber(x, y))
                coords.emplace_back(x, y);

    size_t C = decorations_->getComboCount(); // ==4
    for (size_t i = 0; i < coords.size(); ++i)
        chamberCombo_[coords[i]] = i % C;

    // Finally generate the start‐room’s deco:
    decorations_->generateForChamber(
        curChamber_.x,
        curChamber_.y,
        chamberCombo_[curChamber_]);

    //
    // 6) Create hero & place off-center (room for mob/chest)
    //
    hero_ = party_.front();
    hero_->setIdleScale(0.9f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    //
    // 7) Instantiate mobPool_ by counting 'M'-chambers
    //
    int mobCount = currentFloor_->getMobChamberCount();
    std::vector<std::string> types = {"GhoulMob", "SkeletonMob", "UndeadMob"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        const std::string &nm = types[i % types.size()];
        std::unique_ptr<Mob> m;

        if (nm == "GhoulMob")
            m = std::make_unique<GhoulMob>(nm, 1, 0);
        else if (nm == "SkeletonMob")
            m = std::make_unique<SkeletonMob>(nm, 1, 0);
        else if (nm == "UndeadMob")
            m = std::make_unique<UndeadMob>(nm, 1, 0);
        else
            continue;

        m->initIdleFromFiles(
            Assets::getMobIdleFolder(nm),
            Assets::getMobIdleBase(nm),
            /*count=*/4, /*fps=*/6.f, /*size=*/75.f);

        // Scale mob to match hero height
        auto hb = hero_->getIdleSprite().getLocalBounds();
        auto mb = m->getIdleSprite().getLocalBounds();
        float scale = hb.height / mb.height;
        m->setIdleScale(scale);
        mobPool_.push_back(m.release());
    }

    //
    // 8) Load dialogue JSON
    //
    dialogue_.layout(window_);
    dialogue_.setPlayerName(hero_->getName());
    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");

    // load little bag icon for toggling inventory
    if (!invIconTex_.loadFromFile("assets/images/ui/inventory-icon.png"))
        throw std::runtime_error("Missing inventory icon");
    invIcon_.setTexture(invIconTex_);
    invIcon_.setPosition(10.f, 10.f);

    step_ = tileSize_.x; // unused
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen() && !exitRequested_)
    {
        handleInput();
        if (exitRequested_)
            break;
        float dt = clk.restart().asSeconds();
        decorations_->update(dt);
        hero_->updateIdle(dt);
        for (auto &m : mobPool_)
            m->updateIdle(dt);
        renderScene();
    }
}

void DungeonController::handleInput()
{
    sf::Event ev;
    while (window_.pollEvent(ev))
    {
        // 1) Toggle inventory with I or icon click
        if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::I)
        {
            // DEBUGGING STATEMENT
            std::cout << "I PRESSED" << std::endl;
            showInventory_ = !showInventory_;
            return;
        }
        if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f p(ev.mouseButton.x, ev.mouseButton.y);
            if (invIcon_.getGlobalBounds().contains(p))
            {
                showInventory_ = !showInventory_;
                return;
            }
        }
        // 2) If inventory is shown, skip dungeon input
        if (showInventory_)
        {
            // Close on Esc
            if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape)
            {
                showInventory_ = false;
                return;
            }
            // Click on an icon?
            if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f ms(ev.mouseButton.x, ev.mouseButton.y);
                inventoryGui_.draw(window_, inventory_); // ensure clickables_ is up to date
                for (auto &cl : inventoryGui_.clickables_)
                {
                    if (cl.bounds.contains(ms))
                    {
                        // build choice list
                        std::vector<std::string> opts;
                        {
                            std::string type = cl.item->getType();
                            std::string iname = cl.item->getName();
                            // pick the prompt key
                            std::string prompt = (type == "Potion" ? "consume_prompt"
                                                                   : (inventory_.getEquipped(cl.slot) == cl.item
                                                                          ? "unequip_prompt"
                                                                          : "equip_prompt"));
                            dialogue_.setItemName(iname);
                            dialogue_.setItemSlot(type);

                            dialogue_.startDialogue(prompt);
                            while (dialogue_.isActive())
                            {
                                sf::Event e2;
                                window_.pollEvent(e2);
                                dialogue_.handleInput(e2);
                                window_.clear();
                                drawBackground();
                                dialogue_.draw(window_);
                                window_.display();
                            }
                            auto key = dialogue_.getCurrentKey();
                            std::string slotKey;
                            if (type == "Weapon")
                                slotKey = "WEAPON";
                            else if (type == "Armor_Head")
                                slotKey = "ARMOR_HEAD";
                            else if (type == "Armor_Body")
                                slotKey = "ARMOR_BODY";
                            else if (type == "Armor_Foot")
                                slotKey = "ARMOR_FOOT";
                            else if (type == "Pendant")
                                slotKey = "PENDANT";
                            else if (type == "Potion")
                                slotKey = ""; // n/a

                            if (key == "equip_confirm")
                                inventory_.equipItem(slotKey, cl.item);
                            if (key == "unequip_confirm")
                                inventory_.unequipItem(slotKey);
                            if (key == "consume_confirm")
                                continue;
                            // inventory_.consumePotion(cl.item);
                        }
                        break;
                    }
                }
                return;
            }
            continue;
        }

        if (ev.type == sf::Event::Closed)
        {
            window_.close();
            return;
        }
        if (ev.type == sf::Event::KeyPressed)
        {
            int ox = curChamber_.x, oy = curChamber_.y;
            int nx = ox, ny = oy;
            auto room = currentFloor_->getChamber(ox, oy);
            if (room)
            {
                if (ev.key.code == sf::Keyboard::Left && room->getLeft())
                    nx--;
                if (ev.key.code == sf::Keyboard::Right && room->getRight())
                    nx++;
                if (ev.key.code == sf::Keyboard::Up && room->getUp())
                    ny--;
                if (ev.key.code == sf::Keyboard::Down && room->getDown())
                    ny++;
            }
            if (room && room->hasExit())
            {
                if (ev.key.code == sf::Keyboard::Enter)
                {
                    if (ox != 0 && oy != 0)
                    for (size_t i = 0; i < temp_.size(); ++i)
                    {
                        inventory_.addItemToBackpack(temp_[i]);
                        std::cout << "You've got an item: " << temp_[i]->getName() << std::endl;
                    }
                    exitRequested_ = true;
                    return;
                }
            }
            if (nx != ox || ny != oy)
            {
                // DECORATION ASSIGNMENT
                curChamber_ = {nx, ny};
                currentFloor_->visitChamber(nx, ny);

                // only assign combo on *first* visit
                if (chamberCombo_.find(curChamber_) == chamberCombo_.end())
                {
                    chamberCombo_[curChamber_] = nextDeco_;
                    nextDeco_ = (nextDeco_ + 1) % decorations_->getComboCount();
                }

                // use that chamber’s combo
                size_t combo = chamberCombo_[curChamber_];
                decorations_->generateForChamber(nx, ny, combo);

                auto *c = currentFloor_->getChamber(nx, ny);

                if (c)
                {
                    std::cout
                        << "Chamber @(" << nx << "," << ny << ")\n"
                        << "UP      =" << c->getUp() << "\n"
                        << "DOWN    =" << c->getDown() << "\n"
                        << "LEFT    =" << c->getLeft() << "\n"
                        << "RIGHT   =" << c->getRight() << "\n";
                }

                std::cout << "Rank=" << dungeon_.getRank()
                          << " Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to (" << nx << "," << ny << ") Type="
                          << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();

                // MOB chamber handling block
                if (c && c->getType() == 'M')
                {
                    auto *cm = static_cast<EventChamber *>(c);
                    auto *chamber = static_cast<MobChamber *>(c);

                    // If chamber is already cleared, change mob sprite to skull and skip battle
                    if (chamber->isCleared)
                    {
                        static sf::Texture skullTex;
                        if (skullTex.getSize().x == 0)
                        {
                            if (!skullTex.loadFromFile("assets/images/objects/skull.png"))
                                throw std::runtime_error("Failed to load skull texture");
                        }
                        // Update the mob sprite before returning:
                        mobPool_[currentMobIdx_]->getIdleSprite().setTexture(skullTex, true);
                        mobPool_[currentMobIdx_]->getIdleSprite().setTextureRect(
                            sf::IntRect(0, 0, skullTex.getSize().x, skullTex.getSize().y));
                        currentFloor_->visitChamber(nx, ny);
                        dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
                        dialogue_.layout(window_);
                        continue;
                    }

                    if (!cm->getIsTriggered())
                    {
                        int eid = cm->getEventID();
                        eventManager_.handleEvent(eid, window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }

                        // Combat Logic Here:
                        currentMobIdx_ = nextMobIdx_;
                        nextMobIdx_ = (nextMobIdx_ + 1) % mobPool_.size();
                        std::cout << "[Mob] idx=" << currentMobIdx_
                                  << " type=" << mobPool_[currentMobIdx_]->getName() << "\n";

                        std::vector<Unit *> currentMob;
                        currentMob.push_back(mobPool_[currentMobIdx_]);
                        std::cout << "Size: " << party_.size() << std::endl;
                        std::vector<std::string> itemLoots;
                        for (size_t i = 0; i < currentMob.size(); ++i)
                            {
                                itemLoots.push_back(glbLoot.getLootItem(currentMob[i]->getName()));
                            }

                        BattleManager battleManager(party_, currentMob);
                        CLIObserver cli;
                        battleManager.addObserver(&cli);
                        bool won = battleManager.startBattle();

                        if (won)
                        {
                            chamber->isCleared = true;
                            for (size_t i = 0; i < itemLoots.size(); ++i)
                            {
                                cout << itemLoots[i] << endl;
                                if (itemLoots[i] != "")
                                    temp_.push_back(ItemDatabase::getItem(itemLoots[i]));
                            }
                        }
                        else {
                            exitRequested_ = true;
                            break;
                        }

                        eventManager_.handleEvent(eid, window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                            cm->triggerEvent();
                        }
                    }

                    currentFloor_->visitChamber(nx, ny);
                    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
                    dialogue_.layout(window_);
                    continue;
                }
                // BOSS chamber?
                if (c && c->getType() == 'B')
                {
                    auto *cm = static_cast<EventChamber *>(c);
                    if (!cm->getIsTriggered())
                    {
                        int eid = cm->getEventID();
                        eventManager_.handleEvent(eid, window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }

                        // Combat Logic Here :>

                        // Change dialogue logic (only for final battle)
                        if (eid == 5010)
                        {
                            if (true)
                                eid = 7003;
                            else
                                eid = 7004;
                            eventManager_.partnerJoined(window_);
                        }

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }

                        eventManager_.handleEvent(eid, window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }

                        if (eid == 5009)
                            eventManager_.partnerLeft(window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }
                        cm->triggerEvent();
                    }
                    currentFloor_->visitChamber(nx, ny);
                    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
                    dialogue_.layout(window_);
                    continue;
                }
                // CHEST chamber?
                if (c && c->getType() == 'C')
                {
                    auto *ch = static_cast<ChestChamber *>(c);
                    if (ch->getIsOpened())
                    {
                        dialogue_.startDialogue("chest_already_opened");
                    }
                    else
                    {
                        dialogue_.startDialogue("chest_prompt");
                    }
                    // show dialogue
                    while (dialogue_.isActive())
                    {
                        window_.clear();
                        drawBackground();
                        dialogue_.draw(window_);
                        window_.display();

                        sf::Event e2;
                        if (window_.pollEvent(e2))
                            dialogue_.handleInput(e2);
                    }
                    // if we just opened it, call openChest()
                    if (!ch->getIsOpened() && dialogue_.getCurrentKey() == "chest_opened")
                        ch->openChest();

                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }

                // REGEN chamber?
                if (c && c->getType() == 'R')
                {
                    auto *rg = static_cast<RegenChamber *>(c);
                    if (rg->getIsUsed())
                    {
                        dialogue_.startDialogue("regen_already_used");
                    }
                    else
                    {
                        dialogue_.startDialogue("regen_prompt");
                    }
                    while (dialogue_.isActive())
                    {
                        window_.clear();
                        drawBackground();
                        dialogue_.draw(window_);
                        window_.display();

                        sf::Event e2;
                        if (window_.pollEvent(e2))
                            dialogue_.handleInput(e2);
                    }
                    if (!rg->getIsUsed() && dialogue_.getCurrentKey() == "regen_used")
                        rg->regenerate();

                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }
                if (c && c->getType() == 'E')
                {
                    // 1) Trigger the chamber’s own flag so it won’t re-fire if you walk back:
                    auto *ec = static_cast<EventChamber *>(c);

                    // 2) Grab its eventID:
                    if (!ec->getIsTriggered())
                    {
                        ec->triggerEvent();

                        int eid = ec->getEventID();

                        // 3) Let your EventManager load & start the right dialogue:
                        eventManager_.handleEvent(eid, window_);
                        // cout << "event triggered" << endl;

                        // 5) Run exactly the same mini-loop you use for chest/regen:
                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }

                        if (eid == 1003)
                            eventManager_.partnerJoined(window_);

                        while (dialogue_.isActive())
                        {
                            window_.clear();
                            drawBackground();
                            dialogue_.draw(window_);
                            window_.display();

                            sf::Event e2;
                            if (window_.pollEvent(e2))
                                dialogue_.handleInput(e2);
                        }
                    }
                    currentFloor_->visitChamber(nx, ny);
                    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
                    dialogue_.layout(window_);
                    continue;
                }
            }
        }
    }
}

void DungeonController::drawBackground()
{
    // 1) Draw floor + dynamic objects + hero into sceneRT_
    sceneRT_.clear();
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);

    decorations_->draw(sceneRT_);

    auto *r = currentFloor_->getChamber(curChamber_.x, curChamber_.y);
    if (r)
    {
        // above?
        if (!r->getUp())
        {
            horizontalDoorSpr_.setPosition(
                tileSize_.x * 10.5f, tileSize_.y * 5.f);
            sceneRT_.draw(horizontalDoorSpr_);
        }
        // below?
        if (!r->getDown())
        {
            horizontalDoorSpr_.setPosition(
                tileSize_.x * 10.5f, tileSize_.y * 10.0f);
            sceneRT_.draw(horizontalDoorSpr_);
        }
        // right?
        if (!r->getRight())
        {
            verticalDoorSpr_.setPosition(
                tileSize_.x * 14.0f, tileSize_.y * 7.5f);
            sceneRT_.draw(verticalDoorSpr_);
        }
        // left?
        if (!r->getLeft())
        {
            verticalDoorSpr_.setPosition(
                tileSize_.x * 7.f, tileSize_.y * 7.5f);
            sceneRT_.draw(verticalDoorSpr_);
        }
    }

    if (r)
    {
        char t = r->getType();
        if (t == 'M' && !mobPool_.empty())
        {
            auto *chamber = static_cast<MobChamber *>(r);
            if (chamber->isCleared)
            {
                // If the chamber is cleared, change the mob sprite to a skull.
                static sf::Texture skullTex;
                if (skullTex.getSize().x == 0)
                {
                    if (!skullTex.loadFromFile("assets/images/objects/skull.png"))
                        throw std::runtime_error("Failed to load skull texture");
                }

                // Update the mob sprite to the skull texture.
                auto &m = mobPool_[currentMobIdx_];
                m->getIdleSprite().setTexture(skullTex, true);
                m->getIdleSprite().setTextureRect(sf::IntRect(0, 0, skullTex.getSize().x, skullTex.getSize().y));
            }

            // Continue to draw the mob, now using the skull texture if the chamber is cleared.
            auto &m = mobPool_[currentMobIdx_];
            constexpr float MOB_SCALE = 1.0f;
            m->setIdleScale(MOB_SCALE);
            m->setIdlePosition(
                hero_->getIdlePosition().x + tileSize_.x * 1.5f,
                hero_->getIdlePosition().y - tileSize_.y * 0.5f);
            m->drawIdle(sceneRT_);
        }

        else if (t == 'C')
        {
            constexpr float CHEST_SCALE = 1.0f;
            chestSpr_.setScale(CHEST_SCALE, CHEST_SCALE);
            auto *ch = static_cast<ChestChamber *>(r);
            sf::Sprite &spr = ch->getIsOpened()
                                  ? chestOpenSpr_
                                  : chestSpr_;
            spr.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 1.5f, 0));
            sceneRT_.draw(spr);
        }
        else if (t == 'R')
        {
            constexpr float REGEN_SCALE = 1.0f;
            regenSpr_.setScale(REGEN_SCALE, REGEN_SCALE);
            regenSpr_.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 1.5f, 0));
            sceneRT_.draw(regenSpr_);
        }
    }

    hero_->drawIdle(sceneRT_);
    hero_->setIdleScale(hero_->getIdleScale().x);
    for (auto &anim : torches_)
        anim.draw(sceneRT_);
    sceneRT_.display();

    // 2) Torch‐shader: compute hero's window‐pixel pos exactly as before
    auto h = hero_->getIdlePosition(); // map‐space coords
    // convert to window‐pixels using the same center+scale logic as we draw the RT
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * (tileSize_.x * 0.9f);
    float mapPxH = float(templateRows_) * tileSize_.y;
    constexpr float EXTRA_ZOOM = 1.6f;

    float lightX = (h.x - mapPxW / 2.f) * (mapScaleX_ * EXTRA_ZOOM) + winSz.x / 2.f;
    float lightY = (h.y - mapPxH / 2.f) * (mapScaleY_ * EXTRA_ZOOM) + winSz.y / 2.f;

    torchShader_.setUniform("lightPos", sf::Glsl::Vec2{lightX, lightY});

    // 3) Composite RT→window (centered + zoomed)
    window_.clear();
    window_.setView(window_.getDefaultView());

    sf::Sprite out(sceneRT_.getTexture());
    auto sz = sceneRT_.getTexture().getSize();
    out.setOrigin(sz.x / 2.f, sz.y / 2.f);
    auto ws = window_.getSize();
    out.setPosition(ws.x / 2.f, ws.y / 2.f);
    out.setScale(mapScaleX_ * EXTRA_ZOOM, mapScaleY_ * EXTRA_ZOOM);

    window_.draw(out, &torchShader_);
    hud_.update();
    hud_.draw(window_);
}

void DungeonController::renderScene()
{
    drawBackground();
    window_.draw(invIcon_);
    if (showInventory_)
        inventoryGui_.draw(window_, inventory_);
    window_.display();
}

void DungeonController::renderMinimap() {}
