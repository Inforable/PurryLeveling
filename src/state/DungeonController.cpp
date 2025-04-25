#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <tmxlite/Map.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/Layer.hpp>

// ctor
DungeonController::DungeonController(sf::RenderWindow &win,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(win), hud_(HUD::Mode::Dungeon), mapFile_(tmxFile)
{
    std::srand(unsigned(std::time(nullptr)));
    loadAssets(startRank);

    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    mapCols_ = currentFloor_->getWidth();
    mapRows_ = currentFloor_->getHeight();
    visited_.assign(mapRows_, std::vector<bool>(mapCols_, false));

    curChamber_ = {0, 0};
    visited_[0][0] = true;

    party_.push_back(std::make_unique<Fighter>("Hero"));
    auto hero = party_[0].get();
    hero->initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        /* sheetW */ 100, /* sheetH */ 100,
        /* count */ 6,
        /* subW */ 24, /* subH */ 24,
        /* fps */ 6.f,
        /* displaySize */ 20.f);
    hud_.setUnit(party_[0].get());

    // Center at room 5
    hero->setIdlePosition(16, 16);

    camera_ = window_.getDefaultView();
    camera_.zoom(0.2f);
    auto sz = window_.getSize(); // sf::Vector2u
    sceneRT_.create(sz.x, sz.y);

    torchShader_.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment);
    std::cout << "SUCCESS" << std::endl;
    torchShader_.setUniform("radius", 150.f);
    torchShader_.setUniform("falloff", 200.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);
}

void DungeonController::loadAssets(char rank)
{
    auto &f = *dungeon_.getFloor(dungeon_.getFloorNumber());
    f.generateChambers(rank, 7, 3, 4, 2);
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        party_[0]->updateIdle(dt);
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
            int cx = curChamber_.x, cy = curChamber_.y;
            if (ev.key.code == sf::Keyboard::Left && cx > 0)
                cx--;
            if (ev.key.code == sf::Keyboard::Right && cx < mapCols_ - 1)
                cx++;
            if (ev.key.code == sf::Keyboard::Up && cy > 0)
                cy--;
            if (ev.key.code == sf::Keyboard::Down && cy < mapRows_ - 1)
                cy++;
            curChamber_ = {cx, cy};
            visited_[cy][cx] = true;

            auto *C = currentFloor_->getChamber(cx, cy);
            std::cout
                << "Rank=" << dungeon_.getRank()
                << " Floor=" << dungeon_.getFloorNumber()
                << " Chamber=(" << cx << "," << cy << ")"
                << " Type=" << C->getType()
                << "\n";
        }
    }
}

void DungeonController::updateView()
{
    camera_.setCenter(party_[0]->getIdlePosition());
}

void DungeonController::renderScene()
{
    // render to offscreen
    sceneRT_.clear();
    sceneRT_.setView(camera_);

    // TMX map draw
    tmx::Map map;
    if (!map.load(mapFile_))
        throw std::runtime_error("map load failed");
    auto tilesets = map.getTilesets();
    sf::Texture floorTex, charTex;
    floorTex.loadFromFile(tilesets[0].getImagePath());
    charTex.loadFromFile(tilesets[1].getImagePath());
    floorTex.setSmooth(false);
    charTex.setSmooth(false);
    auto tileU = map.getTileSize();
    if (tileU.x == 0 || tileU.y == 0)
    {
        return;
    }
    else
    {
        for (auto &L : map.getLayers())
        {
            if (L->getType() != tmx::Layer::Type::Tile)
                continue;
            auto &TL = L->getLayerAs<tmx::TileLayer>();
            auto dims = TL.getSize();
            auto &tiles = TL.getTiles();
            sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
            unsigned fG = tilesets[0].getFirstGID(), cG = tilesets[1].getFirstGID();
            unsigned cols0 = floorTex.getSize().x / tileU.x,
                     cols1 = charTex.getSize().x / tileU.x;
            for (unsigned y = 0; y < dims.y; y++)
                for (unsigned x = 0; x < dims.x; x++)
                {
                    unsigned i = x + y * dims.x, gid = tiles[i].ID;
                    if (!gid)
                        continue;
                    bool isChar = gid >= cG;
                    unsigned first = isChar ? cG : fG,
                             cols = isChar ? cols1 : cols0,
                             local = gid - first;
                    float tx = (local % cols) * tileU.x,
                          ty = (local / cols) * tileU.y;
                    int v = i * 4;
                    va[v + 0].position = {x * tileU.x, y * tileU.y};
                    va[v + 1].position = {(x + 1) * tileU.x, y * tileU.y};
                    va[v + 2].position = {(x + 1) * tileU.x, (y + 1) * tileU.y};
                    va[v + 3].position = {x * tileU.x, (y + 1) * tileU.y};
                    va[v + 0].texCoords = {tx, ty};
                    va[v + 1].texCoords = {tx + tileU.x, ty};
                    va[v + 2].texCoords = {tx + tileU.x, ty + tileU.y};
                    va[v + 3].texCoords = {tx, ty + tileU.y};
                }
            auto &tex = (L->getName() == "Objects" ? charTex : floorTex);
            sceneRT_.draw(va, &tex);
        }
    }

    // fighter
    party_[0]->drawIdle(sceneRT_);
    sceneRT_.display();

    // torch
    auto wp = party_[0]->getIdlePosition();
    auto pp = window_.mapCoordsToPixel(wp, camera_);
    torchShader_.setUniform("lightPos", sf::Glsl::Vec2(pp));
    window_.clear();
    window_.setView(window_.getDefaultView());
    window_.draw(sf::Sprite(sceneRT_.getTexture()), &torchShader_);

    // HUD + minimap
    hud_.update();
    hud_.draw(window_);
    renderMinimap();
    window_.display();
}

void DungeonController::renderMinimap()
{
    if (mapCols_ <= 0 || mapRows_ <= 0)
        return; // nothing to draw

    float mmW = 200, mmH = 200;
    float cw = mmW / float(mapCols_);
    float ch = mmH / float(mapRows_);
    sf::RectangleShape cell({cw - 2, ch - 2});
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(1);
    for (int y = 0; y < mapRows_; y++)
    {
        for (int x = 0; x < mapCols_; x++)
        {
            cell.setPosition(10 + x * cw, 10 + y * ch);
            cell.setFillColor(visited_[y][x] ? sf::Color::Green : sf::Color(50, 50, 50));
            window_.draw(cell);
        }
    }
    cell.setFillColor(sf::Color::Red);
    cell.setPosition(10 + curChamber_.x * cw, 10 + curChamber_.y * ch);
    window_.draw(cell);
}