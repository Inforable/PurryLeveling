#pragma once
#include <SFML/Graphics.hpp>
#include "inventory/Inventory.hpp"
#include <map>
#include <string>
#include <vector>

namespace gui
{

    class InventoryGUI
    {
    public:
        InventoryGUI(sf::Font& font_);
        // draw overlay on top of the existing scene
        void draw(sf::RenderTarget &window, const Inventory &inv);

        class Clickable
        {
        public:
            sf::FloatRect bounds;
            std::string slot;
            Item *item;
        };
        std::vector<Clickable> clickables_;

    private:
        static constexpr int SLOT_COLS = 12;
        static constexpr int SLOT_ROWS = 11;
        static constexpr int TILE_W = 16;
        static constexpr int TILE_H = 16;
        float scale_ = 3.0f;

        sf::Texture slotsTex_;
        sf::Sprite slotsSpr_;
        sf::Font& font_;
        std::map<std::string, sf::Texture> iconCache_;

        // lazy‐load icon for itemID → assets/item/{itemID}.png
        sf::Texture &getIcon(const std::string &itemID);
    };

} // namespace gui