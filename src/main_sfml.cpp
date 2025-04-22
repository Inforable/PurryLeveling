#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <iostream>
#include <stdexcept>

int main()
{
    const unsigned WINDOW_W = 1080, WINDOW_H = 720;
    sf::RenderWindow window({WINDOW_W, WINDOW_H}, "TMX Map Display");
    window.setFramerateLimit(60);

    // Load map
    tmx::Map map;
    if (!map.load("assets/map/level1.tmx"))
        throw std::runtime_error("Failed to load TMX map");

    // Load floor tileset
    auto tilesets = map.getTilesets();
    if (tilesets.empty())
        throw std::runtime_error("No tilesets");
    sf::Texture tilesetTex;
    tilesetTex.loadFromFile(tilesets[0].getImagePath());
    tilesetTex.setSmooth(false);

    // Build quads for each TileLayer
    auto tileSize = map.getTileSize();
    unsigned firstGID = tilesets[0].getFirstGID();
    unsigned cols = tilesetTex.getSize().x / tileSize.x;

    std::vector<sf::VertexArray> layers;
    for (auto &L : map.getLayers())
    {
        if (L->getType() != tmx::Layer::Type::Tile)
            continue;
        auto &TL = L->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        auto tiles = TL.getTiles();

        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
        for (unsigned y = 0; y < dims.y; ++y)
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (gid == 0)
                    continue;
                unsigned local = gid - firstGID;
                float tx = (local % cols) * tileSize.x;
                float ty = (local / cols) * tileSize.y;
                int v = i * 4;
                va[v + 0].position = {float(x * tileSize.x), float(y * tileSize.y)};
                va[v + 1].position = {float((x + 1) * tileSize.x), float(y * tileSize.y)};
                va[v + 2].position = {float((x + 1) * tileSize.x), float((y + 1) * tileSize.y)};
                va[v + 3].position = {float(x * tileSize.x), float((y + 1) * tileSize.y)};
                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize.x, ty};
                va[v + 2].texCoords = {tx + tileSize.x, ty + tileSize.y};
                va[v + 3].texCoords = {tx, ty + tileSize.y};
            }
        layers.push_back(std::move(va));
    }

    // Load character tileset
    sf::Texture charTex;
    unsigned charFirstGID = 0, charCols = 0;
    unsigned charW = 0, charH = 0;
    for (auto &ts : map.getTilesets())
    {
        if (ts.getName() == "2D Pixel Dungeon Pack Character")
        {
            charFirstGID = ts.getFirstGID();
            charW = ts.getTileSize().x;
            charH = ts.getTileSize().y;
            charCols = ts.getImageSize().x / charW;
            charTex.loadFromFile(ts.getImagePath());
            charTex.setSmooth(false);
            break;
        }
    }

    // Collect character sprites from ObjectGroup
    std::vector<sf::Sprite> charSprites;
    for (auto &L : map.getLayers())
    {
        if (L->getType() != tmx::Layer::Type::Object)
            continue;
        auto &OG = L->getLayerAs<tmx::ObjectGroup>();
        for (auto &obj : OG.getObjects())
        {
            unsigned gid = obj.getTileID();
            std::cout << "Obj GID=" << gid << " at " << obj.getPosition().x << "," << obj.getPosition().y << "\n";
            if (gid == 0)
                continue;
            unsigned local = gid - charFirstGID;
            int tx = (local % charCols) * charW;
            int ty = (local / charCols) * charH;
            sf::Sprite s(charTex);
            s.setTextureRect({tx, ty, charW, charH});
            s.setPosition(obj.getPosition().x, obj.getPosition().y - charH);
            charSprites.push_back(std::move(s));
        }
    }
    std::cout << "Loaded " << charSprites.size() << " characters\n";

    // Setup view to scale map (544x368) into window
    tmx::Vector2u mapCount = map.getTileCount();
    sf::Vector2f mapPx{float(mapCount.x * tileSize.x),
                       float(mapCount.y * tileSize.y)};
    sf::View view;
    view.setSize(mapPx);
    view.setCenter(mapPx / 2.f);
    window.setView(view);

    // Main loop
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed)
                window.close();

        window.clear();
        for (auto &va : layers)
            window.draw(va, &tilesetTex);
        for (auto &cs : charSprites)
            window.draw(cs);
        window.display();
    }
    return 0;
}