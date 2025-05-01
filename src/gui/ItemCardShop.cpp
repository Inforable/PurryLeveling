#include "../../include/gui/ItemCardShop.hpp"

ItemCardShop::ItemCardShop(Item* item, int price, int stock, sf::Font* font)
    : item(item), price(price), stock(stock), font(font) {
    // Box
    box.setSize({250.f, 120.f});
    box.setFillColor(sf::Color(30, 30, 30));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color::White);

    // Name
    nameText.setFont(*font);
    nameText.setCharacterSize(16);
    nameText.setFillColor(sf::Color::White);
    nameText.setString(item->getName());

    // Rarity
    rarityText.setFont(*font);
    rarityText.setCharacterSize(14);
    rarityText.setFillColor(sf::Color::Yellow);
    rarityText.setString("Rarity: " + item->getRarity());

    // Price
    priceText.setFont(*font);
    priceText.setCharacterSize(14);
    priceText.setFillColor(sf::Color::Green);
    priceText.setString("Price: " + to_string(price));

    // Stock
    stockText.setFont(*font);
    stockText.setCharacterSize(14);
    stockText.setFillColor(sf::Color::Cyan);
    stockText.setString("Stock: " + to_string(stock));

    // Icon
    string path = "assets/item/" + item->getId() + ".png";
    if (!iconTexture.loadFromFile(path)) {
        cerr << "Failed to load icon for item: " << item->getId() << endl;
    } else {
        icon.setTexture(iconTexture);
        icon.setScale(32.f / iconTexture.getSize().x, 32.f / iconTexture.getSize().y);
    }
}

Item* ItemCardShop::getItem() const {
    return item;
}

string ItemCardShop::getItemName() const {
    return item->getName();
}

void ItemCardShop::updateStock(int newStock) {
    stock = newStock;
    stockText.setString("Stock: " + std::to_string(stock));
}

void ItemCardShop::setPosition(float x, float y) {
    box.setPosition(x, y);
    icon.setPosition(x + 10.f, y + 10.f);
    nameText.setPosition(x + 50.f, y + 10.f);
    rarityText.setPosition(x + 50.f, y + 35.f);
    priceText.setPosition(x + 50.f, y + 55.f);
    stockText.setPosition(x + 50.f, y + 75.f);
}

void ItemCardShop::setSelected(bool selected) {
    box.setFillColor(selected ? sf::Color(0, 0, 180) : sf::Color(30, 30, 30));
}

void ItemCardShop::draw(sf::RenderWindow& window) {
    window.draw(box);
    window.draw(icon);
    window.draw(nameText);
    window.draw(rarityText);
    window.draw(priceText);
    window.draw(stockText);
}

sf::FloatRect ItemCardShop::getBounds() const {
    return box.getGlobalBounds();
}