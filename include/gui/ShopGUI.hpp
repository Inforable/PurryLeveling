#ifndef SHOP_GUI_HPP
#define SHOP_GUI_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include "../shop/Shop.hpp"

using namespace std;

class ShopGUI {
private:
    Shop* shop;  // Logika bisnis (list item & harga)
    sf::Font font;
    vector<sf::Text> itemTexts;
    sf::Text titleText;
    int selectedIndex;
    sf::Texture bgTexture;
    sf::Sprite bgSprite;

    void updateDisplay();

public:
    ShopGUI(Shop* shop);
    void handleInput(const sf::Event& event);
    void render(sf::RenderWindow& window);

    void run(sf::RenderWindow& window);
};

#endif
