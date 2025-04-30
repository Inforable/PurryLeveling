#include "../../include/gui/ItemCardShop.hpp"

ItemCardShop::ItemCardShop(Item* item, int price, int stock, sf::Font* font)
    : item(item), price(price), stock(stock), font(font) {
    
    box.setSize({200.f, 120.f});
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(2.f);
    box.setFillColor(sf::Color(30, 30, 30));

    nameText.setFont(*font);
    nameText.setCharacterSize(18);
    nameText.setFillColor(sf::Color::White);
    nameText.setString(item->getName());

    rarityText.setFont(*font);
    rarityText.setCharacterSize(14);
    rarityText.setFillColor(sf::Color::Yellow);
    rarityText.setString("Rarity: " + item->getRarity());

    priceText.setFont(*font);
    priceText.setCharacterSize(14);
    priceText.setFillColor(sf::Color::Green);
    priceText.setString("Price: " + std::to_string(price));

    stockText.setFont(*font);
    stockText.setCharacterSize(14);
    stockText.setFillColor(sf::Color::Cyan);
    stockText.setString("Stock: " + std::to_string(stock));
}

void ItemCardShop::setPosition(float x, float y) {
    box.setPosition(x, y);
    nameText.setPosition(x + 10, y + 10);
    rarityText.setPosition(x + 10, y + 35);
    priceText.setPosition(x + 10, y + 55);
    stockText.setPosition(x + 10, y + 75);
}

void ItemCardShop::setSelected(bool selected) {
    box.setFillColor(selected ? sf::Color(50, 50, 200) : sf::Color(30, 30, 30));
}

void ItemCardShop::draw(sf::RenderWindow& window) {
    window.draw(box);
    window.draw(nameText);
    window.draw(rarityText);
    window.draw(priceText);
    window.draw(stockText);
}