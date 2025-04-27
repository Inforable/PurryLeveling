#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

// ctor: initialize dungeon_ via initializer list
DungeonController::DungeonController(sf::RenderWindow &win,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(win), dungeon_(startRank), hud_(HUD::Mode::Dungeon), mapFile_(tmxFile)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Retrieve dynamic floor
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();

    // Starting chamber at (0,0)
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    // Create player avatar
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_[0].get();
    hero_->initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    // Position sprite at screen center
    // get the local un‐scaled bounds of the sprite
    auto bounds = hero_->getIdleSprite().getLocalBounds();
    // set origin to half‐width/half‐height
    hero_->setIdleOrigin(bounds.width * 0.5f, bounds.height * 0.5f);
    // now placing at window center truly centers the sprite
    auto winSize = window_.getSize();
    hero_->setIdlePosition(winSize.x * 0.5f, winSize.y * 0.5f);

    // Movement step per chamber
    step_ = 50.f;

    // Setup camera & shader
    sceneRT_.create(win.getSize().x, win.getSize().y);

    camera_ = window_.getDefaultView();
    camera_.zoom(0.2f);
    sceneRT_.create(winSize.x, winSize.y);
    if (!torchShader_.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment))
    {
        throw std::runtime_error("Failed to load torch shader");
    }
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 350.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    // Setup TMX Map
    if (!map_.load(tmxFile))
        throw std::runtime_error("Failed to load Ruins TMX");
    auto tilesets = map_.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Need two tilesets");

    sf::Texture floorTex, charTex;
    if (!floorTex_.loadFromFile(tilesets[0].getImagePath()))
        throw std::runtime_error("…");
    if (!objectTex_.loadFromFile(tilesets[1].getImagePath()))
        throw std::runtime_error("…");
    floorTex_.setSmooth(false);
    objectTex_.setSmooth(false);

    floorFirstGID_ = tilesets[0].getFirstGID();
    objectFirstGID_ = tilesets[1].getFirstGID();

    auto tsz = map_.getTileSize();
    tileSize_ = {float(tsz.x), float(tsz.y)};
    floorCols_ = floorTex_.getSize().x / tsz.x;
    objectCols_ = objectTex_.getSize().x / tsz.x;

    // 4) Build VertexArrays
    for (auto &L : map_.getLayers())
    {
        if (L->getType() != tmx::Layer::Type::Tile)
            continue;
        auto &TL = L->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        auto &tiles = TL.getTiles();
        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);

        for (unsigned y = 0; y < dims.y; ++y)
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (!gid)
                    continue;
                bool isChar = gid >= objectFirstGID_;
                unsigned first = isChar ? objectFirstGID_ : floorFirstGID_;
                unsigned cols = isChar ? objectCols_ : floorCols_;
                unsigned local = gid - first;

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
        if (L->getName() == "Objects")
            objectLayers_.push_back(std::move(va));
        else
            floorLayers_.push_back(std::move(va));
    }
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        hero_->updateIdle(dt);
        updateView();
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
            int oldX = curChamber_.x;
            int oldY = curChamber_.y;
            int cx = oldX;
            int cy = oldY;

            // Move if there is a door in that direction
            Chamber *current = currentFloor_->getChamber(oldX, oldY);
            if (current)
            {
                if (ev.key.code == sf::Keyboard::Left && current->getLeft())
                    cx = oldX - 1;
                else if (ev.key.code == sf::Keyboard::Right && current->getRight())
                    cx = oldX + 1;
                else if (ev.key.code == sf::Keyboard::Up && current->getUp())
                    cy = oldY - 1;
                else if (ev.key.code == sf::Keyboard::Down && current->getDown())
                    cy = oldY + 1;
            }

            if (cx != oldX || cy != oldY)
            {
                curChamber_ = {cx, cy};
                currentFloor_->visitChamber(cx, cy);
                Chamber *c = currentFloor_->getChamber(cx, cy);

                // Log
                std::cout << "Rank=" << dungeon_.getRank()
                          << "  Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to chamber (" << cx << "," << cy << ")"
                          << "  Type=" << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();

                // Update sprite position
                hero_->setIdlePosition(
                    basePos_.x + cx * step_,
                    basePos_.y + cy * step_);
            }
        }
    }
}

void DungeonController::updateView()
{
    camera_.setCenter(hero_->getIdlePosition());
}

void DungeonController::renderScene()
{
    // 1) Draw world to offscreen RT
    sceneRT_.clear();
    sceneRT_.setView(camera_);
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);
    for (auto &va : objectLayers_)
        sceneRT_.draw(va, &objectTex_);
    hero_->drawIdle(sceneRT_);
    sceneRT_.display();

    // 2) Apply torch shader
    torchShader_.setUniform("texture", sceneRT_.getTexture());
    auto worldP = hero_->getIdlePosition();
    auto pix = window_.mapCoordsToPixel(worldP, camera_);
    torchShader_.setUniform("lightPos", sf::Glsl::Vec2(pix));

    // 3) Composite to screen
    window_.clear();
    window_.setView(window_.getDefaultView());
    window_.draw(sf::Sprite(sceneRT_.getTexture()), &torchShader_);

    // 4) HUD + minimap overlays
    hud_.update();
    hud_.draw(window_);
    renderMinimap();

    window_.display();
}

void DungeonController::renderMinimap()
{
    // Omitted
}