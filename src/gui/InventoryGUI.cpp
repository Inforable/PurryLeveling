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
    std::string path = "assets/item/" + itemID + ".png";
    if (!tex.loadFromFile(path))
        std::cerr << "Missing icon file: " << path << "\n";
    tex.setSmooth(false);
    return tex;
}

void InventoryGUI::draw(sf::RenderTarget &window, const Inventory &inv)
{
    // 1) darken
    sf::RectangleShape fade({float(window.getSize().x),
                             float(window.getSize().y)});
    fade.setFillColor({0, 0, 0, 180});
    window.draw(fade);

    // 2) center & scale slots grid
    slotsSpr_.setScale(scale_, scale_);
    float W = float(window.getSize().x),
          H = float(window.getSize().y);
    float ow = SLOT_COLS * TILE_W * scale_,
          oh = SLOT_ROWS * TILE_H * scale_;
    sf::Vector2f origin(
        (W - ow) * 0.5f,
        (H - oh) * 0.5f);
    slotsSpr_.setPosition(origin);
    window.draw(slotsSpr_);

    // 3) draw equipped items
    struct Eq
    {
        const char *slot;
        int x, y;
    };
    static const Eq EQPOS[] = {
        {"PENDANT", 2, 2}, {"WEAPON", 2, 3}, {"ARMOR_HEAD", 3, 2}, {"ARMOR_BODY", 3, 3}, {"ARMOR_FOOT", 3, 4}};
    // 3) draw equipped items
    for (auto &e : EQPOS)
        if (Item *it = inv.getEquipped(e.slot))
        {
            sf::Sprite icon(getIcon(it->getId()));
            // fit it into a TILE_W×TILE_H box * scale_:
            auto tsz = icon.getTexture()->getSize();
            float maxW = TILE_W * scale_;
            float maxH = TILE_H * scale_;
            float sx = maxW / float(tsz.x);
            float sy = maxH / float(tsz.y);
            float f = std::min(sx, sy);
            icon.setScale(f, f);

            icon.setPosition(
                origin + sf::Vector2f(e.x * TILE_W * scale_,
                                      e.y * TILE_H * scale_));
            window.draw(icon);
        }

    // 4) draw backpack (8×4) starting at row7,col3
    for (int r = 0; r < Inventory::ROWS; ++r)
    {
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
                {
                    auto texSz = icon.getTexture()->getSize();
                    float maxW = TILE_W * scale_;
                    float maxH = TILE_H * scale_;
                    float sx = maxW / float(texSz.x);
                    float sy = maxH / float(texSz.y);
                    float f = std::min(sx, sy);
                    icon.setScale(f, f);
                }
                icon.setPosition(origin + sf::Vector2f(col * TILE_W * scale_,
                                                       row * TILE_H * scale_));
                window.draw(icon);

                sf::Text txt(std::to_string(drawAmt), font_, 12);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(icon.getPosition());
                txt.setCharacterSize(int(12 * scale_)); // scale text
                window.draw(txt);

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
}