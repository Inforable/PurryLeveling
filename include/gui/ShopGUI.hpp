#ifndef SHOP_GUI_HPP
#define SHOP_GUI_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include "../shop/Shop.hpp"
#include "ItemCardShop.hpp"

using namespace std;

class ShopGUI {
private:
    Shop* shop;  
    sf::Font font;
    // vector<sf::Text> itemTexts;
    vector<ItemCardShop> itemCards;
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
