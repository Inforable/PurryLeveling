// src/gui/InventoryGUI.cpp
#include "gui/InventoryGUI.hpp"
#include <iostream>
#include <filesystem>

using namespace gui;

InventoryGUI::InventoryGUI()
    : scale_(3.f) // 2× UI scale; adjust as needed
{
    // 12×11 slot background
    if (!slotsTex_.loadFromFile("assets/images/ui/inventory-slot.png"))
        std::cerr << "Missing slots-12x11.png\n";
    slotsSpr_.setTexture(slotsTex_);

    if (!font_.loadFromFile("assets/fonts/Silver.ttf"))
        std::cerr << "Missing Silver.ttf\n";
}

sf::Texture &InventoryGUI::getIcon(const std::string &itemID)
{
    auto it = iconCache_.find(itemID);
    if (it != iconCache_.end())
        return it->second;

    auto &tex = iconCache_[itemID];
    std::string path = "assets/item/" + itemID + ".png";
    if (!tex.loadFromFile(path))
        std::cerr << "Missing icon file: " << path << "\n";
    tex.setSmooth(false);
    return tex;
}

void InventoryGUI::draw(sf::RenderTarget &window, const Inventory &inv)
{
    clickables_.clear();

    // 1) Darken
    sf::RectangleShape fade({float(window.getSize().x),
                             float(window.getSize().y)});
    fade.setFillColor({0, 0, 0, 180});
    window.draw(fade);

    // 2) Center & scale slots grid
    slotsSpr_.setScale(scale_, scale_);
    float W = float(window.getSize().x),
          H = float(window.getSize().y);
    float ow = SLOT_COLS * TILE_W * scale_,
          oh = SLOT_ROWS * TILE_H * scale_;
    sf::Vector2f origin((W - ow) * .5f, (H - oh) * .5f);
    slotsSpr_.setPosition(origin);
    window.draw(slotsSpr_);

    // 3) Draw equipped items
    struct Eq
    {
        const char *slot;
        int x, y;
    };
    static const Eq EQPOS[] = {
        {"PENDANT", 2, 2},
        {"WEAPON", 2, 3},
        {"ARMOR_HEAD", 3, 2},
        {"ARMOR_BODY", 3, 3},
        {"ARMOR_FOOT", 3, 4}};
    for (auto &e : EQPOS)
    {
        if (Item *it = inv.getEquipped(e.slot))
        {
            sf::Sprite icon(getIcon(it->getId()));
            // fit into TILE_W×TILE_H
            auto tsz = icon.getTexture()->getSize();
            float maxW = TILE_W * scale_, maxH = TILE_H * scale_;
            float sx = maxW / tsz.x, sy = maxH / tsz.y;
            float f = std::min(sx, sy);
            icon.setScale(f, f);
            icon.setPosition(origin + sf::Vector2f(e.x * TILE_W * scale_,
                                                   e.y * TILE_H * scale_));
            window.draw(icon);
            // record clickable
            clickables_.push_back({icon.getGlobalBounds(),
                                   e.slot,
                                   it});
        }
    }

    // 4) Draw backpack (8×4) starting at row7,col3
    for (int r = 0; r < Inventory::ROWS; ++r)
        for (int c = 0; c < Inventory::COLS; ++c)
        {
            Item *it = inv.getBackpackSlot(r, c);
            int count = inv.getBackpackCount(r, c);
            if (!it || count <= 0)
                continue;

            int idx = r * Inventory::COLS + c;
            int row = 7 + idx / 8, col = 3 + idx % 8;
            int left = count;
            while (left > 0)
            {
                int drawAmt = std::min(left, 64);
                sf::Sprite icon(getIcon(it->getId()));
                // fit icon
                auto tsz = icon.getTexture()->getSize();
                float maxW = TILE_W * scale_, maxH = TILE_H * scale_;
                float sx = maxW / tsz.x, sy = maxH / tsz.y;
                float f = std::min(sx, sy);
                icon.setScale(f, f);

                icon.setPosition(origin + sf::Vector2f(col * TILE_W * scale_,
                                                       row * TILE_H * scale_));
                window.draw(icon);

                // count text
                sf::Text txt(std::to_string(drawAmt), font_, int(12 * scale_));
                txt.setFillColor(sf::Color::White);
                txt.setPosition(icon.getPosition());
                window.draw(txt);

                // clickable
                clickables_.push_back({icon.getGlobalBounds(),
                                       std::to_string(r) + "_" + std::to_string(c),
                                       it});

                left -= drawAmt;
                if (++col >= 3 + 8)
                {
                    col = 3;
                    ++row;
                }
                if (row >= 7 + 4)
                    break;
            }
        }
}