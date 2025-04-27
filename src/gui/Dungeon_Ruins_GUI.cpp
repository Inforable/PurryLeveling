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
    window.setTitle("Dungeon: Ruins");

    // load font
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf");

    // 1b) zoomed view
    sf::View view = window.getDefaultView();
    view.zoom(0.2f);

    // 2) Load TMX
    tmx::Map map;
    if (!map.load("assets/map/ruins/level1.tmx"))
        throw std::runtime_error("Failed to load Ruins TMX");

    // 3) Grab tilesets
    auto tilesets = map.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Ruins map needs two tilesets");

    // Floor texture
    sf::Texture floorTex;
    floorTex.loadFromFile(tilesets[0].getImagePath());
    floorTex.setSmooth(false);
    unsigned floorFirstGID = tilesets[0].getFirstGID();

    // Object/character texture
    sf::Texture charTex;
    charTex.loadFromFile(tilesets[1].getImagePath());
    charTex.setSmooth(false);
    unsigned charFirstGID = tilesets[1].getFirstGID();

    // tile size
    auto tszU = map.getTileSize(); // tmx::Vector2u
    sf::Vector2f tileSize(tszU.x, tszU.y);
    unsigned floorCols = floorTex.getSize().x / tszU.x;
    unsigned charCols = charTex.getSize().x / tszU.x;

    // 4) Build floor & object VertexArrays
    std::vector<sf::VertexArray> floorLayers, charLayers;
    for (auto &layerPtr : map.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;

        auto &TL = layerPtr->getLayerAs<tmx::TileLayer>();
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
                bool isChar = gid >= charFirstGID;
                unsigned first = isChar ? charFirstGID : floorFirstGID;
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

        if (layerPtr->getName() == "Objects")
            charLayers.push_back(std::move(va));
        else
            floorLayers.push_back(std::move(va));
    }

    // 5) Instantiate Fighter at 16px size
    Fighter fighter("Syafiq");
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);

    HUD hud(HUD::Mode::Dungeon);
    hud.setUnit(&fighter);
    string name = fighter.getName();
    
    // 6) Dialogue intro
    DialogueManager dm;
    dm.layout(window);
    dm.loadDialogueFromFile("data/dialogue/act1/chapter1.json");
    dm.setPlayerName(name);
    dm.startDialogue("mission1_intro");

    // base = room5 center tile
    sf::Vector2f base{16 * tileSize.x, 11 * tileSize.y};
    fighter.setIdlePosition(base.x, base.y);

    // 6) movement setup (3×3 grid)
    int room = 5, COLS = 3, ROWS = 3;
    sf::Vector2f stepH{tileSize.x * 8.f, 0.f};
    sf::Vector2f stepV{0.f, tileSize.y * 6.f};
    auto updatePos = [&]()
    {
        int idx = room - 1;
        int col = idx % COLS, row = idx / COLS;
        sf::Vector2f delta = stepH * float(col - 1) + stepV * float(row - 1);
        fighter.setIdlePosition(base.x + delta.x,
                                base.y + delta.y);
        std::cout << "Room " << room
                  << " at (" << col << "," << row << ")\n";
    };
    updatePos();

    // apply zoomed view
    window.setView(view);

    // 7) Main loop
    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Event ev;
        // inside runRuins(event loop):
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return; // back to menu

            if (ev.type == sf::Event::Resized)
                dm.layout(window);
                
            if (dm.isActive()) dm.handleInput(ev);

            else

            if (ev.type == sf::Event::KeyPressed)
            {
                int idx = room - 1, col = idx % COLS, row = idx / COLS;

                // — Return to menu on Enter in room 5 —
                if (ev.key.code == sf::Keyboard::Enter && room == 5)
                    return;

                switch (ev.key.code)
                {
                case sf::Keyboard::Left:
                    if (col > 0)
                    {
                        room--;
                        updatePos();
                    }
                    break;
                case sf::Keyboard::Right:
                    if (col < COLS - 1)
                    {
                        room++;
                        updatePos();
                    }
                    break;
                case sf::Keyboard::Up:
                    if (row > 0)
                    {
                        room -= COLS;
                        updatePos();
                    }
                    break;
                case sf::Keyboard::Down:
                    if (row < ROWS - 1)
                    {
                        room += COLS;
                        updatePos();
                    }
                    break;
                default:
                    break;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        fighter.updateIdle(dt);

        // recenter view on fighter
        view.setCenter(fighter.getIdlePosition());
        window.setView(view);

        window.clear(sf::Color::Black);
        for (auto &va : floorLayers)
            window.draw(va, &floorTex);
        for (auto &va : charLayers)
            window.draw(va, &charTex);
        fighter.drawIdle(window);

        hud.update();
        hud.draw(window);
        dm.draw(window);

        window.display();
    }
}