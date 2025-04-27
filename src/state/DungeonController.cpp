// src/state/DungeonController.cpp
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
    // 1) Load and bake the 21×15 “template” room
    //
    if (!map_.load(tmxFile))
        throw std::runtime_error("Failed to load template: " + tmxFile);
    auto tileset = map_.getTilesets().front();

    if (!floorTex_.loadFromFile(tileset.getImagePath()))
        throw std::runtime_error("Failed to load tileset image");
    floorTex_.setSmooth(false);

    firstGID_ = tileset.getFirstGID();
    auto tsz = map_.getTileSize();
    tileSize_ = {float(tsz.x), float(tsz.y)};
    unsigned cols = floorTex_.getSize().x / tsz.x;

    unsigned templateCols = 0, templateRows = 0;
    floorLayers_.clear();
    for (auto &layerPtr : map_.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;
        auto &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        templateCols = dims.x;
        templateRows = dims.y;
        auto &tiles = TL.getTiles();

        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
        for (unsigned y = 0; y < dims.y; ++y)
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (gid == 0)
                    continue;
                unsigned local = gid - firstGID_;

                float tx = (local % cols) * tileSize_.x;
                float ty = (local / cols) * tileSize_.y;
                int v = i * 4;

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
        break; // only first layer
    }

    //
    // 2) Figure out our map <→ window scale
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols) * tileSize_.x;
    float mapPxH = float(templateRows) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;

    //
    // 3) Allocate our offscreen buffer at *map* resolution
    //
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 4) Torch shader
    //
    if (!torchShader_.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 350.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build the *dynamic* dungeon backend
    //
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    //
    // 6) Create our hero, place in the *center* of the map
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_[0].get();
    hero_->initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    // center origin & put at map midpoint
    auto bounds = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(bounds.width / 2.f, bounds.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f, mapPxH / 2.f);

    //
    // 7) Movement step (unused, hero never moves onscreen)
    //
    step_ = tileSize_.x;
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
                          << " Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to chamber (" << nx << "," << ny << ")"
                          << " Type=" << currentFloor_->getChamber(nx, ny)->getType()
                          << "\n";
                currentFloor_->printFloorRevealed();
            }
        }
    }
}

void DungeonController::renderScene()
{
    // 1) Draw map + hero into sceneRT_
    sceneRT_.clear();
    // default view of sceneRT_ is (0..mapPxW, 0..mapPxH)
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);
    hero_->drawIdle(sceneRT_);
    sceneRT_.display();

    // 2) Figure out hero’s position *in window pixels* for the shader
    auto heroScene = hero_->getIdlePosition(); // in [0..mapPxW,0..mapPxH]
    sf::Glsl::Vec2 lightWindow{heroScene.x * mapScaleX_,
                               heroScene.y * mapScaleY_};
    torchShader_.setUniform("lightPos", lightWindow);

    // 3) Composite that RT to the screen (scaled up)
    window_.clear();
    window_.setView(window_.getDefaultView());

    // build your output‐sprite
    sf::Sprite out(sceneRT_.getTexture());

    // 1) make its origin the center of the render‐texture
    auto rtSize = sceneRT_.getTexture().getSize();
    out.setOrigin(rtSize.x / 2.f, rtSize.y / 2.f);

    // 2) move that origin to the window's center
    auto winSz = window_.getSize();
    out.setPosition(winSz.x / 2.f, winSz.y / 2.f);

    // 3) apply your scale (mapScale × extra zoom)
    constexpr float EXTRA_ZOOM = 1.2f;
    out.setScale(mapScaleX_ * EXTRA_ZOOM, mapScaleY_ * EXTRA_ZOOM);

    // draw with torch shader
    window_.draw(out, &torchShader_);

    // 4) HUD atop everything
    hud_.update();
    hud_.draw(window_);
    window_.display();
}

void DungeonController::renderMinimap()
{
    // (Nothing yet)
}
