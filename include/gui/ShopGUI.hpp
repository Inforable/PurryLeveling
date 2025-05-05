#ifndef SHOP_GUI_HPP
#define SHOP_GUI_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include "../shop/Shop.hpp"
#include "ItemCardShop.hpp"
#include "InventoryGUI.hpp"

using namespace std;

class ShopGUI {
private:
    Shop* shop; // Buat ambil data dari config shop.txt
    sf::Font font;
    sf::Text titleText;
    sf::Texture bgTexture;
    sf::Sprite bgSprite;

    vector<string> categories = {"All", "Armor_Head", "Armor_Body", "Armor_Foot", "Weapon", "Potion", "Pendant"};
    int selectedCategoryIndex = 0;
    int selectedIndex = 0;
    int selectedLocalIndex = 0;
    int currentPage = 0;
    const int itemsPerPage = 6;

    vector<sf::Text> categoryTexts;
    vector<sf::FloatRect> categoryRects;

    // vector<sf::Text> itemTexts;
    map<string, vector<ItemCardShop>> groupedItems;
    vector<ItemCardShop> itemCards;

    sf::Text backText;
    sf::FloatRect backBounds;
    bool shouldExit = false;

    int playerGold = 1000; // Nanti diganti sama uang player
    sf::Text goldText;

    sf::Text buyText;
    sf::FloatRect buyBounds;
    sf::Text notifText;
    sf::Clock notifClock;
    bool showNotif = false;

    int buyQuantity = 1;
    sf::Text quantityText;
    sf::Text plusButton, minusButton;
    sf::FloatRect plusBounds, minusBounds;

    sf::Text sellText;
    sf::FloatRect sellBounds;
    bool isSellingMode = false;

    Inventory* inventory;
    gui::InventoryGUI inventoryGUI;

    void updateDisplay();
    void updateSidebar();
    void renderSidebar(sf::RenderWindow& window);

public:
    ShopGUI(Shop* shop, Inventory* inventory);
    void Buy();
    void Sell(Item* item, int quantity);
    void handleInput(const sf::Event& event, sf::RenderWindow& window);
    void render(sf::RenderWindow& window);
    void run(sf::RenderWindow& window);
};

void runShop(sf::RenderWindow& window, ItemDatabase& itemDB, Shop& shop, Inventory& inv);

#endif
