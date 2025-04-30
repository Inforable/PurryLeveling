#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include "item/Item.hpp"
#include "shop/Shop.hpp"

class ItemCardShop {
    private:
    Item* item;
    int price;
    int stock;
    sf::Font* font;
    sf::RectangleShape box;
    sf::Text nameText, rarityText, priceText, stockText;
    sf::Sprite icon;
    sf::Texture iconTexture;

public:
    ItemCardShop(Item* item, int price, int stock, sf::Font* font);
    void setPosition(float x, float y);
    void setSelected(bool selected);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
};