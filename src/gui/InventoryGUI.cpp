#include "gui/InventoryGUI.hpp"
#include <filesystem>
#include <iostream>

using namespace gui;

InventoryGUI::InventoryGUI()
{
    // 12×11 slot background
    slotsTex_.loadFromFile("assets/images/ui/inventory-slot.png");
    slotsSpr_.setTexture(slotsTex_);
    font_.loadFromFile("assets/fonts/Silver.ttf");
}

sf::Texture &InventoryGUI::getIcon(const std::string &itemID)
{
    auto it = iconCache_.find(itemID);
    if (it != iconCache_.end())
        return it->second;

    auto &tex = iconCache_[itemID];
    std::string path = "assets/images/item/" + itemID + ".png";
    if (!tex.loadFromFile(path))
        std::cerr << "Missing icon file: " << path << "\n";
    tex.setSmooth(false);
    return tex;
}

void InventoryGUI::draw(sf::RenderTarget &window, const Inventory &inv)
{
    // dark overlay
    sf::RectangleShape fade({float(window.getSize().x),
                             float(window.getSize().y)});
    fade.setFillColor({0, 0, 0, 180});
    window.draw(fade);

    // center the slots grid
    float px = (window.getSize().x - SLOT_COLS * TILE_W) * .5f;
    float py = (window.getSize().y - SLOT_ROWS * TILE_H) * .5f;
    sf::Vector2f origin(px, py);
    slotsSpr_.setPosition(origin);
    window.draw(slotsSpr_);

    // draw equipped items at fixed coords
    struct Eq
    {
        const char *slot;
        int x, y;
    };
    static const Eq equip[] = {
        {"Pendant", 3, 3},
        {"Weapon", 3, 4},
        {"Head", 4, 3},
        {"Body", 4, 4},
        {"Foot", 4, 5},
    };
    for (auto &e : equip)
    {
        if (auto *it = inv.getEquipped(e.slot))
        {
            sf::Sprite icon(getIcon(it->getId()));
            icon.setPosition(origin + sf::Vector2f(e.x * TILE_W, e.y * TILE_H));
            window.draw(icon);
        }
    }

    // draw backpack in 8×4 area starting at row=7,col=3
    for (int r = 0; r < Inventory::ROWS; ++r)
    {
        for (int c = 0; c < Inventory::COLS; ++c)
        {
            auto *it = inv.getBackpackSlot(r, c);
            int cnt = inv.getBackpackCount(r, c);
            if (!it || cnt <= 0)
                continue;

            int idx = r * Inventory::COLS + c;
            int row = 7 + idx / 8;
            int col = 3 + idx % 8;

            int left = cnt;
            while (left > 0)
            {
                int drawAmt = std::min(left, 64);
                sf::Sprite icon(getIcon(it->getId()));
                icon.setPosition(origin + sf::Vector2f(col * TILE_W, row * TILE_H));
                window.draw(icon);

                sf::Text txt(std::to_string(drawAmt), font_, 12);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(icon.getPosition());
                window.draw(txt);

                left -= drawAmt;
                ++col;
                if (col >= 3 + 8)
                {
                    col = 3;
                    ++row;
                }
                if (row >= 7 + 4)
                    break;
            }
        }
    }
}