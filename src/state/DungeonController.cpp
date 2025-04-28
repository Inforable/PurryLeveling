#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

DungeonController::DungeonController(sf::RenderWindow &window,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(window), dungeon_(startRank), hud_(HUD::Mode::Dungeon)
{
    std::srand(unsigned(std::time(nullptr)));

    //
    // 1) Load the 21×15 template room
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

    // Bake only the first layer
    unsigned templateCols = 0, templateRows = 0;
    for (auto &layerPtr : map_.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;

        auto const &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        templateCols = dims.x;
        templateRows = dims.y;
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
        break; // only the first tile layer
    }

    //
    // 2) Compute the map → window scale
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols) * tileSize_.x;
    float mapPxH = float(templateRows) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;

    //
    // 3) Create offscreen buffer at *map* resolution
    //
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 4) Load mob & chest textures
    //
    if (!mobTex_.loadFromFile("assets/images/unit/mob/mob.png"))
        throw std::runtime_error("Missing mob.png");
    if (!chestTex_.loadFromFile("assets/images/objects/chest.png"))
        throw std::runtime_error("Missing chest.png");
    mobTex_.setSmooth(false);
    chestTex_.setSmooth(false);

    //
    // 5) Torch shader
    //
    if (!torchShader_.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 350.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 6) Build dynamic dungeon backend
    //
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    //
    // 7) Create hero and center it in map-space
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_.back().get();
    hero_->initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    // center origin & position
    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    // hero_->setIdlePosition(mapPxW / 2.f, mapPxH / 2.f);
    hero_->setIdlePosition(
        mapPxW / 2.f - tileSize_.x,
        mapPxH / 2.f);
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        hero_->updateIdle(dt);
        renderScene();
    }
}

void DungeonController::handleInput()
{
    sf::Event ev;
    while (window_.pollEvent(ev))
    {
        if (ev.type == sf::Event::Closed)
            window_.close();

        if (ev.type == sf::Event::KeyPressed)
        {
            int ox = curChamber_.x, oy = curChamber_.y;
            int nx = ox, ny = oy;
            Chamber *room = currentFloor_->getChamber(ox, oy);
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

                std::cout << "Rank=" << dungeon_.getRank()
                          << "  Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to chamber (" << nx << "," << ny << ")"
                          << "  Type=" << currentFloor_->getChamber(nx, ny)->getType()
                          << "\n";
                currentFloor_->printFloorRevealed();
            }
        }
    }
}

void DungeonController::renderScene()
{
    // 1) Draw floor into sceneRT_
    sceneRT_.clear();
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);

    // 2) Based on current chamber type, draw mob or chest
    Chamber *here = currentFloor_->getChamber(curChamber_.x, curChamber_.y);
    if (here)
    {
        sf::Sprite spr;
        if (here->getType() == 'M')
        {
            spr.setTexture(mobTex_);
            spr.setOrigin(8.f, 8.f); // 16×16 → origin at center
            // place to the RIGHT of hero
            spr.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 0.5f, 0.f));
            sceneRT_.draw(spr);
        }
        else if (here->getType() == 'C')
        {
            spr.setTexture(chestTex_);
            spr.setOrigin(8.f, 8.f);
            // place to the LEFT of hero
            spr.setPosition(
                hero_->getIdlePosition() - sf::Vector2f(tileSize_.x * 0.5f, 0.f));
            sceneRT_.draw(spr);
        }
    }

    // 3) Draw hero on top
    hero_->drawIdle(sceneRT_);
    sceneRT_.display();

    // 4) Tell torch where our hero is (in window coords)
    auto h = hero_->getIdlePosition(); // map coords
    sf::Glsl::Vec2 lightWindow{h.x * mapScaleX_, h.y * mapScaleY_};
    torchShader_.setUniform("lightPos", lightWindow);

    // 5) Composite out→screen, centered + scaled + extra zoom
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
