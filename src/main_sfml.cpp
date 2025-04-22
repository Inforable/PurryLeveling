#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <iostream>
#include <stdexcept>

int main()
{
    // 1) Create your 1080×720 window
    const unsigned WINDOW_W = 1080, WINDOW_H = 720;
    sf::RenderWindow window({WINDOW_W, WINDOW_H}, "Tiled 3‑Layer Demo");
    window.setFramerateLimit(60);

    // 2) Load the TMX map
    tmx::Map map;
    if (!map.load("assets/map/level1.tmx"))
        throw std::runtime_error("Failed to load TMX map");

    // 3) Grab the two tilesets (must be in this order in the TMX)
    auto tilesets = map.getTilesets();
    if (tilesets.size() < 2)
        throw std::runtime_error("Map needs exactly two tilesets");

    // --- Floor / ornament texture (first TS) ---
    sf::Texture floorTex;
    floorTex.loadFromFile(tilesets[0].getImagePath());
    floorTex.setSmooth(false);
    unsigned floorFirstGID = tilesets[0].getFirstGID();
    auto tileSize = map.getTileSize();
    unsigned floorCols = floorTex.getSize().x / tileSize.x;

    // --- Character texture (second TS) ---
    sf::Texture charTex;
    charTex.loadFromFile(tilesets[1].getImagePath());
    charTex.setSmooth(false);
    unsigned charFirstGID = tilesets[1].getFirstGID();
    unsigned charCols = tilesets[1].getImageSize().x / tileSize.x;

    // 4) Build VertexArrays
    std::vector<sf::VertexArray> floorLayers;
    std::vector<sf::VertexArray> charLayers;

    for (auto &layerPtr : map.getLayers())
    {
        // only process tile layers
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;

        auto &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        auto &tiles = TL.getTiles();

        // create a VA sized for all tiles in this layer
        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);

        for (unsigned y = 0; y < dims.y; ++y)
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (gid == 0)
                    continue; // empty cell

                // determine which TS to use by comparing GID
                bool isChar = gid >= charFirstGID;

                unsigned local = isChar
                                     ? gid - charFirstGID
                                     : gid - floorFirstGID;
                unsigned cols = isChar ? charCols : floorCols;

                float tx = float((local % cols) * tileSize.x);
                float ty = float((local / cols) * tileSize.y);

                int v = i * 4;
                // positions in world
                va[v + 0].position = {x * float(tileSize.x), y * float(tileSize.y)};
                va[v + 1].position = {(x + 1) * float(tileSize.x), y * float(tileSize.y)};
                va[v + 2].position = {(x + 1) * float(tileSize.x), (y + 1) * float(tileSize.y)};
                va[v + 3].position = {x * float(tileSize.x), (y + 1) * float(tileSize.y)};
                // UVs into the chosen TS
                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize.x, ty};
                va[v + 2].texCoords = {tx + tileSize.x, ty + tileSize.y};
                va[v + 3].texCoords = {tx, ty + tileSize.y};
            }

        // sort the completed VA by layer name
        if (layerPtr->getName() == "Objects")
            charLayers.push_back(std::move(va));
        else
            floorLayers.push_back(std::move(va));
    }

    // 5) Fit the map exactly into the window via a custom view
    auto mapCount = map.getTileCount();
    sf::Vector2f mapPx{
        mapCount.x * float(tileSize.x),
        mapCount.y * float(tileSize.y)};
    sf::View view(sf::FloatRect(0, 0, mapPx.x, mapPx.y));
    window.setView(view);

    // 6) Main render loop
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
            if (ev.type == sf::Event::Closed)
                window.close();

        window.clear(sf::Color::Black);

        // draw floor + ornament layers with floorTex
        for (auto &va : floorLayers)
            window.draw(va, &floorTex);

        // draw characters with charTex
        for (auto &va : charLayers)
            window.draw(va, &charTex);

        window.display();
    }

    return 0;
}
