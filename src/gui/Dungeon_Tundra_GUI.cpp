// src/gui/Dungeon_Tundra_GUI.cpp
#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <iostream>
#include <stdexcept>
#include "character/Fighter.hpp"
#include "gui/HUD.hpp"

void runTundra(sf::RenderWindow &window)
{
    window.setTitle("Dungeon: Tundra");

    // —————————————————————————
    // 1) Load font
    // —————————————————————————
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf");

    // —————————————————————————
    // 2) Prepare zoomed view
    // —————————————————————————
    sf::View view = window.getDefaultView();
    view.zoom(0.2f);

    // —————————————————————————
    // 3) Prepare offscreen buffer + shader
    // —————————————————————————
    sf::RenderTexture sceneRT;
    if (!sceneRT.create(window.getSize().x, window.getSize().y))
        throw std::runtime_error("Failed to create sceneRT");

    sf::Shader torch;
    if (!torch.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch.frag – check your path!");

    // Set constants once
    torch.setUniform("radius", 200.f);
    torch.setUniform("falloff", 250.f);
    // Always bind the sprite’s texture via CurrentTexture
    torch.setUniform("texture", sf::Shader::CurrentTexture);

    // —————————————————————————
    // 4) Load TMX map + build vertex arrays
    // —————————————————————————
    tmx::Map map;
    if (!map.load("assets/map/ruins/level1_33x23.tmx"))
        throw std::runtime_error("Failed to load Tundra TMX");

    auto tilesets = map.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Tundra map needs two tilesets");

    sf::Texture floorTex, charTex;
    if (!floorTex.loadFromFile(tilesets[0].getImagePath()) ||
        !charTex.loadFromFile(tilesets[1].getImagePath()))
        throw std::runtime_error("Failed to load one of the tileset textures");
    floorTex.setSmooth(false);
    charTex.setSmooth(false);

    unsigned floorFirstGID = tilesets[0].getFirstGID();
    unsigned charFirstGID = tilesets[1].getFirstGID();
    auto tszU = map.getTileSize();
    sf::Vector2f tileSize(float(tszU.x), float(tszU.y));
    unsigned floorCols = floorTex.getSize().x / tszU.x;
    unsigned charCols = charTex.getSize().x / tszU.x;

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

    // —————————————————————————
    // 5) Instantiate Fighter + HUD
    // —————————————————————————
    Fighter fighter("Syafiq");
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);

    HUD hud(HUD::Mode::Dungeon);
    hud.setUnit(&fighter);

    // Center at room 5
    sf::Vector2f base{16 * tileSize.x, 11 * tileSize.y};
    fighter.setIdlePosition(base.x, base.y);

    // 3×3 room grid
    int room = 5, COLS = 3, ROWS = 3;
    sf::Vector2f stepH{tileSize.x * 8.f, 0.f}, stepV{0.f, tileSize.y * 6.f};
    auto updatePos = [&]()
    {
        int idx = room - 1;
        int col = idx % COLS, row = idx / COLS;
        sf::Vector2f d = stepH * float(col - 1) + stepV * float(row - 1);
        fighter.setIdlePosition(base.x + d.x, base.y + d.y);
        std::cout << "Room " << room
                  << " at (" << col << "," << row << ")\n";
    };
    updatePos();

    // —————————————————————————
    // 6) Main loop
    // —————————————————————————
    window.setView(view);
    sf::Clock clock;

    while (window.isOpen())
    {
        // — handle events
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return;

            if (ev.type == sf::Event::KeyPressed)
            {
                int idx = room - 1;
                int col = idx % COLS, row = idx / COLS;

                if (ev.key.code == sf::Keyboard::Enter && room == 5)
                    return;
                if (ev.key.code == sf::Keyboard::Left && col > 0)
                    --room;
                if (ev.key.code == sf::Keyboard::Right && col < COLS - 1)
                    ++room;
                if (ev.key.code == sf::Keyboard::Up && row > 0)
                    room -= COLS;
                if (ev.key.code == sf::Keyboard::Down && row < ROWS - 1)
                    room += COLS;

                updatePos();
            }
        }

        // — update animation
        float dt = clock.restart().asSeconds();
        fighter.updateIdle(dt);

        view.setCenter(fighter.getIdlePosition());
        sceneRT.setView(view);

        // — draw world into offscreen texture
        sceneRT.clear();
        sceneRT.setView(view);

        for (auto &va : floorLayers)
            sceneRT.draw(va, &floorTex);
        for (auto &va : charLayers)
            sceneRT.draw(va, &charTex);
        fighter.drawIdle(sceneRT);

        sceneRT.display();

        // — debug: dump once to disk
        static bool dumped = false;
        if (!dumped)
        {
            sceneRT.getTexture().copyToImage().saveToFile("debug_scene.png");
            dumped = true;
        }

        // — apply torch shader
        auto worldP = fighter.getIdlePosition();
        auto pix = window.mapCoordsToPixel(worldP, view);
        auto sz = window.getSize();
        // Y-flip so gl_FragCoord.y matches:
        sf::Glsl::Vec2 lightPos{pix.x, float(sz.y) - pix.y};
        torch.setUniform("lightPos", lightPos);

        // — draw final composition
        window.clear();
        window.setView(window.getDefaultView());
        window.draw(sf::Sprite(sceneRT.getTexture()), &torch);

        hud.update();
        hud.draw(window);

        window.display();
    }
}
