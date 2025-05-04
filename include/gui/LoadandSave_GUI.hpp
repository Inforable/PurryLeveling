#pragma once
#include <SFML/Graphics.hpp>
#include "item/ItemDatabase.hpp"
#include "shop/Shop.hpp"
#include "inventory/Inventory.hpp"
#include "unit/character/Character.hpp"
#include "textbox/Textbox.hpp"
#include <string>
#include <vector>
#include <memory>

class LoadandSaveGUI
{
public:
    LoadandSaveGUI(std::string &sharedConfigPath, ItemDatabase &db_,
                   Shop &shop_,
                   /*Inventory &inv_,*/ std::vector<unique_ptr<Character>> &chara,
                   sf::RenderWindow &win, 
                   sf::Font& font);
    // Run the load/save screen; returns when user hits Back
    void run(sf::RenderWindow &window);

private:
    enum Option
    {
        LoadConfig = 0,
        SaveConfig = 1,
        Back = 2
    };
    int selected_;
    std::string &configPath_;
    Textbox pathInput_;
    bool editingPath_ = false;

    // Data
    ItemDatabase &db_;
    Shop &shop_;
    // Inventory &inv_;
    std::vector<std::unique_ptr<Character>> &char_;

    // SFML UI
    sf::Font& font_;
    sf::Text title_;
    sf::Text info_;
    std::vector<sf::Text> buttons_;
    sf::Texture bgTex_;
    sf::Sprite bgSpr_;
    sf::RenderWindow &win;

    // Actions
    void actionLoad();
    void actionSave();
    void updateInfo();
    std::string pickDirectory();
};