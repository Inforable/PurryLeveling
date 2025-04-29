#include "state/DungeonController.hpp"

void runRuins(sf::RenderWindow &window, char startRank)
{
    DungeonController dc(window, startRank,
        "assets/map/ruins/template_21x15.tmx");
    dc.run();
}

void runRuins(sf::RenderWindow& window, std::vector<ChamberBlueprint>& ruinsBp)
{
    Floor fixedFloor(1, 'C', ruinsBp);
    DungeonController dc(window,
                         std::move(fixedFloor),
                         ruinsBp,
                         "assets/map/ruins/template_21x15.tmx");
    dc.run();
}

// src/gui/Dungeon_Ruins_GUI.cpp
#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <iostream>
#include <stdexcept>
#include "character/Fighter.hpp"
#include "util/DialogueManager.hpp"
#include "gui/HUD.hpp"

void runRuins(sf::RenderWindow &window)
{
    // 1) Camera & torch shader
    sf::View gameView = window.getDefaultView();
    gameView.zoom(0.2f);

    sf::RenderTexture sceneRT;
    sceneRT.create(window.getSize().x, window.getSize().y);

    sf::Shader torch;
    torch.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment);
    torch.setUniform("radius", 150.f);
    torch.setUniform("falloff", 100.f);

    // 3) Load TMX map
    tmx::Map map;
    if (!map.load("assets/map/ruins/level1_66x46.tmx"))
        throw std::runtime_error("Failed to load Ruins TMX");
    auto tilesets = map.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Need two tilesets");

    sf::Texture floorTex, charTex;
    floorTex.loadFromFile(tilesets[0].getImagePath());
    charTex.loadFromFile(tilesets[1].getImagePath());
    floorTex.setSmooth(false);
    charTex.setSmooth(false);
    unsigned floorGID = tilesets[0].getFirstGID();
    unsigned charGID = tilesets[1].getFirstGID();

    auto tsz = map.getTileSize();
    sf::Vector2f tileSize(tsz.x, tsz.y);
    unsigned floorCols = floorTex.getSize().x / tsz.x;
    unsigned charCols = charTex.getSize().x / tsz.x;

    // 4) Build VertexArrays
    std::vector<sf::VertexArray> floorLayers, charLayers;
    for (auto &L : map.getLayers())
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
                bool isChar = gid >= charGID;
                unsigned first = isChar ? charGID : floorGID;
                unsigned cols = isChar ? charCols : floorCols;
                unsigned local = gid - first;

                float tx = (local % cols) * tileSize.x;
                float ty = (local / cols) * tileSize.y;
                int v = i * 4;
                va[v + 0].position = {x * tileSize.x, y * tileSize.y};
                va[v + 1].position = {(x + 1) * tileSize.x, y * tileSize.y};
                va[v + 2].position = {(x + 1) * tileSize.x, (y + 1) * tileSize.y};
                va[v + 3].position = {x * tileSize.x, (y + 1) * tileSize.y};
                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize.x, ty};
                va[v + 2].texCoords = {tx + tileSize.x, ty + tileSize.y};
                va[v + 3].texCoords = {tx, ty + tileSize.y};
            }
        if (L->getName() == "Objects")
            charLayers.push_back(std::move(va));
        else
            floorLayers.push_back(std::move(va));
    }

    // 5) Fighter + HUD
    Fighter fighter("Hero");
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);
    HUD hud(HUD::Mode::Dungeon);
    hud.setUnit(&fighter);
    sf::Vector2f base{16 * tileSize.x, 11 * tileSize.y};
    fighter.setIdlePosition(base.x, base.y);

    // 6) Movement
    int room = 5, COLS = 3, ROWS = 3;
    sf::Vector2f stepH{8 * tileSize.x, 0}, stepV{0, 6 * tileSize.y};
    auto updatePos = [&]()
    {
        int idx = room - 1, col = idx % COLS, row = idx / COLS;
        sf::Vector2f d = stepH * float(col - 1) + stepV * float(row - 1);
        fighter.setIdlePosition(base.x + d.x, base.y + d.y);
        std::cout << "Room " << room
                  << " at (" << col << "," << row << ")\n";
    };
    updatePos();

    // Dialogue & dungeon loop
    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return;
            else if (ev.type == sf::Event::KeyPressed)
            {
                int idx = room - 1, col = idx % COLS, row = idx / COLS;
                if (ev.key.code == sf::Keyboard::Enter && room == 5)
                    return;
                if (ev.key.code == sf::Keyboard::Left && col > 0)
                    room--;
                if (ev.key.code == sf::Keyboard::Right && col < COLS - 1)
                    room++;
                if (ev.key.code == sf::Keyboard::Up && row > 0)
                    room -= COLS;
                if (ev.key.code == sf::Keyboard::Down && row < ROWS - 1)
                    room += COLS;
                updatePos();
            }
        }

        float dt = clock.restart().asSeconds();
        fighter.updateIdle(dt);

        // render to texture
        sceneRT.clear();
        sceneRT.setView(gameView);
        for (auto &va : floorLayers)
            sceneRT.draw(va, &floorTex);
        for (auto &va : charLayers)
            sceneRT.draw(va, &charTex);
        fighter.drawIdle(sceneRT);
        sceneRT.display();

        // apply torch shader
        torch.setUniform("texture", sceneRT.getTexture());
        auto worldP = fighter.getIdlePosition();
        auto pixP = window.mapCoordsToPixel(worldP, gameView);
        // torch.setUniform("lightPos", sf::Vector2f(pixP));
        torch.setUniform("lightPos", sf::Glsl::Vec2(pixP));

        window.clear();
        window.setView(window.getDefaultView());
        window.draw(sf::Sprite(sceneRT.getTexture()), &torch);
        hud.update();
        hud.draw(window);
        window.display();
    }
}