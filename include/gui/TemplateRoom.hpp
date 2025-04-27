// include/gui/TemplateRoom.hpp
#pragma once

#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <stdexcept>
#include <string>
#include <vector>

class TemplateRoom
{
public:
    TemplateRoom() = default;

    // Load a one‑room TMX; only the first Tile layer is used.
    void load(const std::string &tmxPath)
    {
        tmx::Map map;
        if (!map.load(tmxPath))
            throw std::runtime_error("Failed to load template: " + tmxPath);

        // single tileset for the room
        auto const &tileset = map.getTilesets().front();
        if (!floorTexture_.loadFromFile(tileset.getImagePath()))
            throw std::runtime_error("Failed to load texture: " + tileset.getImagePath());
        floorTexture_.setSmooth(false);

        // record tile size
        auto tsz = map.getTileSize();
        tileSize_ = {float(tsz.x), float(tsz.y)};

        // build geometry for the first (and only) tile layer
        floorLayers_.clear();
        for (auto const &layerPtr : map.getLayers())
        {
            if (layerPtr->getType() != tmx::Layer::Type::Tile)
                continue;

            auto const &TL = layerPtr->getLayerAs<tmx::TileLayer>();
            auto dims = TL.getSize();
            auto const &tiles = TL.getTiles();
            sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);

            unsigned firstGID = tileset.getFirstGID();
            unsigned cols = floorTexture_.getSize().x / tsz.x;

            for (unsigned y = 0; y < dims.y; ++y)
                for (unsigned x = 0; x < dims.x; ++x)
                {
                    unsigned i = x + y * dims.x;
                    unsigned gid = tiles[i].ID;
                    if (gid == 0)
                        continue;

                    unsigned local = gid - firstGID;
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

            // Only the first tile layer is needed; break after one
            floorLayers_.push_back(std::move(va));
            break;
        }
    }

    // Draw the room into the render target, no transforms.
    void draw(sf::RenderTarget &rt) const
    {
        for (auto const &va : floorLayers_)
            rt.draw(va, &floorTexture_);
    }

    // Access tile size if needed
    const sf::Vector2f &getTileSize() const { return tileSize_; }

private:
    sf::Vector2f tileSize_;
    sf::Texture floorTexture_;
    std::vector<sf::VertexArray> floorLayers_;
};