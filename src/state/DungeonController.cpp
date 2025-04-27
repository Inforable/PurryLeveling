// src/state/DungeonController.cpp
#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include "mob/Mob.hpp"
#include "assets/Assets.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

DungeonController::DungeonController(sf::RenderWindow &window,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(window),
      dungeon_(startRank),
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
    unsigned cols = floorTex_.getSize().x / tsz.x;

    // Bake only the first tile layer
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

        for (unsigned y = 0; y < dims.y; ++y)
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
        floorLayers_.push_back(std::move(va));
        break;
    }

    //
    // 2) Compute map->window scale & allocate RT
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * tileSize_.x;
    float mapPxH = float(templateRows_) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 3) Load mob, Chest, Regen
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw std::runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);

    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw std::runtime_error("Missing chest.png");
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f,
                        chestTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing regen.png");
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f,
                        regenTex_.getSize().y / 2.f);

    //
    // 4) Torch shader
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
    // 7) Create hero & place off‐center
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_.back().get();
    hero_->initIdleFromSheet(
        Assets::getFighterIdlePath(),
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    // move hero one tile left of map midpoint
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    // 6) Instantiate mobPool_ by counting 'M'‐chambers
    //
    int W = currentFloor_->getWidth(), H = currentFloor_->getHeight();
    int mobCount = currentFloor_->getMobChamberCount();

    std::vector<std::string> types = {
        "skeleton1", "skeleton2", "skull", "vampire"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        auto &nm = types[i % types.size()];
        auto m = std::make_unique<Mob>(nm, 1, 0);
        auto folder = Assets::getMobIdleFolder(nm);
        auto base = Assets::getMobIdleBase(nm);
        m->initIdleFromFiles(folder, base, /*count=*/4, /*fps=*/6.f, /*size=*/75.f);
        auto heroBounds = hero_->getIdleSprite().getLocalBounds();
        auto mobBounds = m->getIdleSprite().getLocalBounds();
        // center mob origin
        float scale = heroBounds.height / mobBounds.height;
        m->getIdleSprite().setScale(scale, scale);
        mobPool_.push_back(std::move(m));
    }

    step_ = tileSize_.x; // (unused)
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        hero_->updateIdle(dt);
        // animate all mobs off‐screen too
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

                // grab the chamber pointer once
                Chamber *c = currentFloor_->getChamber(nx, ny);

                // if it's a mob‐room, pick the next mob
                if (c && c->getType() == 'M')
                {
                    currentMobIdx_ = nextMobIdx_;
                    nextMobIdx_ = (nextMobIdx_ + 1) % mobPool_.size();

                    // DEBUG log:
                    std::cout
                        << "[Mob] entered chamber @(" << nx << "," << ny << ")"
                        << "  idx=" << currentMobIdx_
                        << "  type=" << mobPool_[currentMobIdx_]->getName()
                        << "\n";
                }

                std::cout << "Rank=" << dungeon_.getRank()
                          << "  Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to chamber (" << nx << "," << ny << ")"
                          << "  Type=" << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();
            }
        }
    }
}

void DungeonController::renderScene()
{
    // 1) draw floor
    sceneRT_.clear();
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);

    // 2) if mob‐room, draw the selected Mob to the right of hero
    auto room = currentFloor_->getChamber(curChamber_.x, curChamber_.y);
    if (room)
    {
        char t = room->getType();
        if (t == 'M' && !mobPool_.empty())
        {
            auto &mob = mobPool_[currentMobIdx_];
            constexpr float MOB_SCALE = 1.0f;
            mob->setIdleScale(MOB_SCALE);
            mob->setIdlePosition(
                hero_->getIdlePosition().x + tileSize_.x * 1.5f,
                hero_->getIdlePosition().y - tileSize_.y * 0.5f);
            mob->drawIdle(sceneRT_);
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

    // 3) hero on top
    hero_->drawIdle(sceneRT_);
    sceneRT_.display();

    // 4) torch light
    auto h = hero_->getIdlePosition();
    sf::Glsl::Vec2 lightWindow{h.x * mapScaleX_, h.y * mapScaleY_};
    torchShader_.setUniform("lightPos", lightWindow);

    // 5) composite
    window_.clear();
    window_.setView(window_.getDefaultView());
    sf::Sprite out(sceneRT_.getTexture());
    auto rtSz = sceneRT_.getTexture().getSize();
    out.setOrigin(rtSz.x / 2.f, rtSz.y / 2.f);
    auto winSz = window_.getSize();
    out.setPosition(winSz.x / 2.f, winSz.y / 2.f);
    constexpr float EXTRA_ZOOM = 1.4f;
    out.setScale(mapScaleX_ * EXTRA_ZOOM, mapScaleY_ * EXTRA_ZOOM);
    window_.draw(out, &torchShader_);

    // 6) HUD
    hud_.update();
    hud_.draw(window_);
    window_.display();
}

void DungeonController::renderMinimap() {}
