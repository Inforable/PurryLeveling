#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <iostream>
#include <stdexcept>
#include "character/Fighter.hpp"

int main()
{
    // 1) Window
    const unsigned WINDOW_W = 1080, WINDOW_H = 720;
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_W, WINDOW_H),
        "Tiled 3‑Layer Demo");
    window.setFramerateLimit(60);

    // 1b) View
    sf::View view = window.getDefaultView();
    view.zoom(.2f);

    // 2) Load the TMX map
    tmx::Map map;
    if (!map.load("assets/map/template/level1.tmx"))
        throw std::runtime_error("Failed to load TMX map");

    // 3) Grab the two tilesets
    auto tilesets = map.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Map needs exactly two tilesets");

    // Floor texture
    sf::Texture floorTex;
    floorTex.loadFromFile(tilesets[0].getImagePath());
    floorTex.setSmooth(false);
    unsigned floorFirstGID = tilesets[0].getFirstGID();
    auto tileSizeU = map.getTileSize(); // tmx::Vector2u
    sf::Vector2f tileSize(tileSizeU.x, tileSizeU.y);
    unsigned floorCols = floorTex.getSize().x / tileSizeU.x;

    // Character-object tiles (Objects layer)
    sf::Texture charTex;
    charTex.loadFromFile(tilesets[1].getImagePath());
    charTex.setSmooth(false);
    unsigned charFirstGID = tilesets[1].getFirstGID();
    unsigned charCols = tilesets[1].getImageSize().x / tileSizeU.x;

    // 4) Build floor & object VAs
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
                if (gid == 0)
                    continue;

                bool isChar = gid >= charFirstGID;
                unsigned local = isChar
                                     ? gid - charFirstGID
                                     : gid - floorFirstGID;
                unsigned cols = isChar ? charCols : floorCols;

                float tx = float((local % cols)) * tileSize.x;
                float ty = float((local / cols)) * tileSize.y;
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

    // 5) Instantiate Fighter + 16px idle animation, start at room 5 (tile 17,12)
    Fighter fighter("Hero");
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 22.f);
    // fighter.setIdlePosition(500 * tileSize.x, 16 * tileSize.y);

    std::cout << tileSize.x << std::endl;

    // 6) Room movement setup
    int room = 5;
    const int COLS = 3, ROWS = 3;
    sf::Vector2f stepH{tileSize.x * 8.f, 0.f};
    sf::Vector2f stepV{0.f, tileSize.y * 6.f};
    sf::Vector2f base{15.8 * tileSize.x, 10.8 * tileSize.y};
    auto updatePos = [&]()
    {
        int idx = room - 1;
        int col = idx % COLS; // 0..2
        int row = idx / COLS; // 0..2
        // room (1,1) => delta=(0,0); room 5 => col=1,row=1
        sf::Vector2f delta = stepH * float(col - 1) + stepV * float(row - 1);
        fighter.setIdlePosition(base.x + delta.x,
                                base.y + delta.y);
        std::cout << "Room " << room
                  << " -> (" << col << "," << row << ")\n";
    };
    updatePos();

    // 7) Fit the map into the window
    // tmx::Vector2u mc = map.getTileCount();
    // sf::Vector2f mapPx{
    //     mc.x * tileSize.x,
    //     mc.y * tileSize.y};
    // sf::View view(sf::FloatRect(0, 0, mapPx.x, mapPx.y));
    // window.setView(view);

    // 8) Main loop
    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                window.close();

            if (ev.type == sf::Event::KeyPressed)
            {
                int idx = room - 1;
                int col = idx % COLS;
                int row = idx / COLS;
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

        sf::Vector2f fp = fighter.getIdlePosition();
        view.setCenter(fp);
        window.setView(view);

        window.clear(sf::Color::Black);

        // draw floor + ornament layers
        for (auto &va : floorLayers)
            window.draw(va, &floorTex);

        // draw objects/charLayers from TMX
        for (auto &va : charLayers)
            window.draw(va, &charTex);

        // draw your Fighter
        fighter.drawIdle(window);

        window.display();
    }

    return 0;
}