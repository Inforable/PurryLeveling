// src/main_sfml.cpp
#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include "gui/Dungeon_Choice_GUI.hpp"
#include "gui/LoadandSave_GUI.hpp"
#include "gui/Gacha.hpp"
#include "unit/character/Character.hpp"
#include <iostream>
#include <vector>
#include <string>

// Config Data
ItemDatabase globalItemDB;
Shop globalShop;
Inventory globalInv;

// Character Party
std::vector<std::unique_ptr<Character>> party_;

// forward declarations
void runDungeonChoice(sf::RenderWindow &window, Inventory &inv);
void runShop(sf::RenderWindow &win);
void runTavern(sf::RenderWindow &win);
void runLoadandSave(sf::RenderWindow &win);

// 
// MAIN MENU GUI HELPER
// 
int showMenu(sf::RenderWindow &win,
             sf::Sprite &bg,
             sf::Font &font,
             const std::vector<std::string> &items)
{
    const unsigned W = win.getSize().x;
    const unsigned H = win.getSize().y;
    std::vector<sf::Text> texts;
    for (auto &s : items)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(sf::Color::White);
        texts.push_back(t);
    }
    // center the whole menu block, then shift up a little
    const float spacing = 100.f;
    float blockHeight = spacing * (texts.size() - 1);
    float startY = (H - blockHeight) / 2.f - 50;
    for (size_t i = 0; i < texts.size(); ++i)
    {
        float x = (W - texts[i].getGlobalBounds().width) * .5f;
        float y = startY + i * spacing;
        texts[i].setPosition(x, y);
    }

    int sel = 0;
    while (win.isOpen())
    {
        sf::Event e;
        while (win.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return -1;
            if (e.type == sf::Event::KeyPressed)
            {
                if (e.key.code == sf::Keyboard::Up)
                    sel = (sel + texts.size() - 1) % texts.size();
                if (e.key.code == sf::Keyboard::Down)
                    sel = (sel + 1) % texts.size();
                if (e.key.code == sf::Keyboard::Enter)
                    return sel;
            }
        }
        for (size_t i = 0; i < texts.size(); ++i)
            texts[i].setFillColor(i == sel
                                      ? sf::Color::Yellow
                                      : sf::Color::White);

        win.clear();
        win.draw(bg);
        for (auto &t : texts)
            win.draw(t);
        win.display();
    }
    return -1;
}

int main()
{
    const unsigned W = 1080, H = 720;
    sf::RenderWindow window({W, H}, "ZZZ");
    window.setFramerateLimit(60);

    // CONFIG PATH
    std::string configPath;

    //
    // LOAD DEFAULT CONFIG
    //
    configPath = "assets/default_config";

    globalItemDB.loadItem(configPath + "/item.txt");
    globalShop.loadShop(configPath + "/shop.txt");

    {
        std::ifstream in1(configPath + "/backpack.txt");
        globalInv.loadBackpack(in1, globalItemDB);
    }
    {
        std::ifstream in2(configPath + "/equipment.txt");
        globalInv.loadEquipment(in2, globalItemDB);
    }

    // DEBUG DEFAULT CONFIG
    globalItemDB.printItem();
    globalShop.printShop();
    globalInv.printInventory();

    // 
    // LOAD BACKGROUND
    // 
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/main-menu-bg.png"))
        return -1;
    sf::Sprite bgSpr(bgTex);
    auto imgSz = bgTex.getSize();
    float scale = std::max(W / (float)imgSz.x, H / (float)imgSz.y);
    bgSpr.setScale(scale, scale);
    bgSpr.setPosition((W - imgSz.x * scale) * .5f,
                      (H - imgSz.y * scale) * .5f);

    // 
    // LOAD FONT
    // 
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf");

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 0;
        }
        window.clear();
        window.draw(bgSpr);
        window.display();
        break;
    }

    // 
    // MAIN MENU
    // 
    std::vector<std::string> menu = {
        "ENTER DUNGEON", "SHOP", "TAVERN", "LOAD/SAVE", "GACHA", "EXIT"};
    while (window.isOpen())
    {
        // 
        // PROMPT PILIH CHARACTER DULU
        // 
        
        window.setTitle("ZZZ");
        int choice = showMenu(window, bgSpr, font, menu);
        if (choice < 0 || choice == 5)
            break;

        switch (choice)
        {
        case 0:
            runDungeonChoice(window, globalInv);
            break;
        case 1:
            runShop(window);
            break;
        case 2:
            runTavern(window);
            break;
        case 3:
        {
            LoadandSaveGUI gui(configPath, globalItemDB, globalShop, globalInv, window);
            gui.run(window);
            // globalInv.printInventory();
            // globalShop.printShop();
            // globalItemDB.printItem();
        }
        break;
        case 4:
        {
            GachaAnimation gacha(window);
            gacha.run();
        }
        break;
        default:
            break;
        }
        // reset view
        window.setView(window.getDefaultView());
    }

    return 0;
}