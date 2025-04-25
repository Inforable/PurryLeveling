// src/main_sfml.cpp
#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include "gui/Dungeon_Choice_GUI.hpp"
#include <iostream>
#include <vector>
#include <string>

// forward declarations
void runDungeonChoice(sf::RenderWindow &window);
void runShop(sf::RenderWindow &win);
void runTavern(sf::RenderWindow &win);

// show vertical menu, return index or ‑1
int showMenu(sf::RenderWindow &win,
             sf::Sprite &bg,
             sf::Font &font,
             const std::vector<std::string> &items)
{
    const unsigned W = win.getSize().x;
    std::vector<sf::Text> texts;
    for (auto &s : items)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(sf::Color::White);
        texts.push_back(t);
    }
    for (size_t i = 0; i < texts.size(); ++i)
    {
        float x = (W - texts[i].getGlobalBounds().width) * .5f;
        float y = 200.f + i * 100.f;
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
    sf::RenderWindow window({W, H}, "My Game");
    window.setFramerateLimit(60);

    // load background (cover‑fit)
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/main-menu-bg.png"))
        return -1;
    sf::Sprite bgSpr(bgTex);
    auto imgSz = bgTex.getSize();
    float scale = std::max(W / (float)imgSz.x, H / (float)imgSz.y);
    bgSpr.setScale(scale, scale);
    bgSpr.setPosition((W - imgSz.x * scale) * .5f,
                      (H - imgSz.y * scale) * .5f);

    // load font
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf");

    // 1) Dialogue intro
    DialogueManager dm;
    dm.layout(window);
    dm.loadDialogueFromFile("data/dialogue/act1/chapter1.json");
    dm.setPlayerName("Ash");
    dm.startDialogue("mission1_intro");

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return 0;
            if (e.type == sf::Event::Resized)
                dm.layout(window);
            else
                dm.handleInput(e);
        }
        window.clear();
        window.draw(bgSpr);
        dm.draw(window);
        window.display();
        if (dm.isActive())
            break;
    }

    // 2) Main menu
    std::vector<std::string> menu = {
        "ENTER DUNGEON", "SHOP", "TAVERN", "EXIT"};
    while (window.isOpen())
    {
        window.setTitle("My Game");
        int choice = showMenu(window, bgSpr, font, menu);
        if (choice < 0 || choice == 3)
            break;

        switch (choice)
        {
        case 0:
            runDungeonChoice(window);
            break;
        case 1:
            runShop(window);
            break;
        case 2:
            runTavern(window);
            break;
        default:
            break;
        }
        // reset view
        window.setView(window.getDefaultView());
    }

    return 0;
}