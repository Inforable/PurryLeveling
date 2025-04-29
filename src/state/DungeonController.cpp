// src/state/DungeonController.cpp
#include "state/DungeonController.hpp"
#include "dungeon/ChamberBlueprint.hpp"
#include "character/Fighter.hpp"
#include "mob/Mob.hpp"
#include "assets/Assets.hpp"
#include "util/DialogueManager.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

DungeonController::DungeonController(sf::RenderWindow &window,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(window),
      dungeon_(startRank),
      dialogue_(),
      eventManager_(&dialogue_),
      hud_(HUD::Mode::Dungeon)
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
    // 3) Load chest & regen textures
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw std::runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f, chestTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing " + Assets::getRegenPath());
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f, regenTex_.getSize().y / 2.f);

    //
    // 4) Torch shader (radius + falloff supplied, texture bound once)
    //
    if (!torchShader_.loadFromFile(Assets::getTorchFrag(), sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 350.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build dynamic backend & initial chamber
    //
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    //
    // 6) Create hero & place off-center (room for mob/chest)
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_.back().get();
    hero_->initIdleFromSheet(
        Assets::getFighterIdlePath(),
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    //
    // 7) Instantiate mobPool_ by counting 'M'-chambers
    //
    int mobCount = currentFloor_->getMobChamberCount();
    std::vector<std::string> types = {"skeleton1", "skeleton2", "skull", "vampire"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        auto &nm = types[i % types.size()];
        auto m = std::make_unique<Mob>(nm, 1, 0);
        m->initIdleFromFiles(
            Assets::getMobIdleFolder(nm),
            Assets::getMobIdleBase(nm),
            /*count=*/4, /*fps=*/6.f, /*size=*/75.f);
        // scale mob to match hero height
        auto hb = hero_->getIdleSprite().getLocalBounds();
        auto mb = m->getIdleSprite().getLocalBounds();
        float scale = hb.height / mb.height;
        m->setIdleScale(scale);
        mobPool_.push_back(std::move(m));
    }

    //
    // 8) Load dialogue JSON
    //
    dialogue_.layout(window_);
    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");

    step_ = tileSize_.x; // unused
}

DungeonController::DungeonController(sf::RenderWindow& window,
                                     Floor &&fixedFloor, 
                                     std::vector<ChamberBlueprint> const& blueprint,
                                     const std::string& tmxFile)
    : window_(window),
      dungeon_(),
      dialogue_(),
      eventManager_(&dialogue_),
      hud_(HUD::Mode::Dungeon)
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
    // 3) Load chest & regen textures
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw std::runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f, chestTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing " + Assets::getRegenPath());
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f, regenTex_.getSize().y / 2.f);

    //
    // 4) Torch shader (radius + falloff supplied, texture bound once)
    //
    if (!torchShader_.loadFromFile(Assets::getTorchFrag(), sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 350.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build dynamic backend & initial chamber
    //
    fixedFloor.printFloor();
    currentFloor_ = &fixedFloor;
    curChamber_    = { 0, 0 };
    currentFloor_->visitChamber(0, 0);

    //
    // 6) Create hero & place off-center (room for mob/chest)
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_.back().get();
    hero_->initIdleFromSheet(
        Assets::getFighterIdlePath(),
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    //
    // 7) Instantiate mobPool_ by counting 'M'-chambers
    //
    int mobCount = currentFloor_->getMobChamberCount();
    std::vector<std::string> types = {"skeleton1", "skeleton2", "skull", "vampire"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        auto &nm = types[i % types.size()];
        auto m = std::make_unique<Mob>(nm, 1, 0);
        m->initIdleFromFiles(
            Assets::getMobIdleFolder(nm),
            Assets::getMobIdleBase(nm),
            /*count=*/4, /*fps=*/6.f, /*size=*/75.f);
        // scale mob to match hero height
        auto hb = hero_->getIdleSprite().getLocalBounds();
        auto mb = m->getIdleSprite().getLocalBounds();
        float scale = hb.height / mb.height;
        m->setIdleScale(scale);
        mobPool_.push_back(std::move(m));
    }

    //
    // 8) Load dialogue JSON
    //
    dialogue_.layout(window_);
    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");

    step_ = tileSize_.x; // unused
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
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
            if (nx != ox || ny != oy)
            {
                curChamber_ = {nx, ny};
                currentFloor_->visitChamber(nx, ny);
                auto *c = currentFloor_->getChamber(nx, ny);

                // MOB chamber?
                if (c && c->getType() == 'M')
                {
                    currentMobIdx_ = nextMobIdx_;
                    nextMobIdx_ = (nextMobIdx_ + 1) % mobPool_.size();
                    std::cout << "[Mob] idx=" << currentMobIdx_
                              << " type=" << mobPool_[currentMobIdx_]->getName() << "\n";
                }
                // CHEST chamber?
                if (c && c->getType() == 'C')
                {
                    dialogue_.startDialogue("chest_prompt");
                    while (dialogue_.isActive())
                    {
                        window_.clear();
                        drawBackground();        // draw room+hero+HUD
                        dialogue_.draw(window_); // overlay
                        window_.display();

                        sf::Event e2;
                        if (window_.pollEvent(e2))
                            dialogue_.handleInput(e2);
                    }
                    if (dialogue_.getCurrentKey() == "chest_opened")
                        static_cast<ChestChamber *>(c)->openChest();
                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }
                // REGEN chamber?
                if (c && c->getType() == 'R')
                {
                    dialogue_.startDialogue("regen_prompt");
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
                    if (dialogue_.getCurrentKey() == "regen_used")
                        static_cast<RegenChamber *>(c)->regenerate();
                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }
                if ( c && c->getType() == 'E')
                {   
                    // 1) Trigger the chamber’s own flag so it won’t re-fire if you walk back:
                    auto *ec = static_cast<EventChamber*>(c);

                    // 2) Grab its eventID:
                    if(!ec->getIsTriggered())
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
                    }  
                    currentFloor_->visitChamber(nx, ny);
                    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
                    dialogue_.layout(window_);
                    continue;
                }

                std::cout << "Rank=" << dungeon_.getRank()
                          << " Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to (" << nx << "," << ny << ") Type="
                          << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();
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

    auto room = currentFloor_->getChamber(curChamber_.x, curChamber_.y);
    if (room)
    {
        char t = room->getType();
        if (t == 'M' && !mobPool_.empty())
        {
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
            chestSpr_.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 0.5f, 0));
            sceneRT_.draw(chestSpr_);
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
    sceneRT_.display();

    // 2) Torch‐shader: compute hero's window‐pixel pos exactly as before
    auto h = hero_->getIdlePosition(); // map‐space coords
    // convert to window‐pixels using the same center+scale logic as we draw the RT
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * tileSize_.x;
    float mapPxH = float(templateRows_) * tileSize_.y;
    constexpr float EXTRA_ZOOM = 1.4f;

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
    window_.display();
}

void DungeonController::renderMinimap() {}
