<<<<<<< HEAD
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
    sf::RenderWindow window({W, H}, "ZZZ");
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
=======
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"
#include "unit/mob/Mob.hpp"
#include "unit/mob/SkeletonMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/LastingEffect.hpp"
int main()
{
    // 1) background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/tiles/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    unsigned int w = bgTex.getSize().x;
    unsigned int h = bgTex.getSize().y;

    sf::RenderWindow win({w, h}, "SFML Sprite Animation");
    win.setFramerateLimit(60);

    // 2) instantiate heroes
    Fighter fighter("Fighter");
    Assassin assassin("Assassin");
    Mage mage("Mage");
    Berserker berserker("Berserker");
    Necromancer necro("Necromancer");

    // load their idle animations
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
    assassin.initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
    mage.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 125.f);
    berserker.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
    necro.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 125.f);

    std::vector<Unit *> heroes = {
        &fighter, &assassin, &mage, &berserker, &necro};

    // 3) instantiate mobs
    // std::vector<Mob> mobs = {
    //     Mob("skeleton1", 1, 10),
    //     Mob("skeleton2", 1, 12),
    //     Mob("skull", 1, 15),
    //     Mob("vampire", 1, 20)};
    // for (auto &m : mobs)
    //     m.initIdleFromFiles(
    //         "assets/images/unit/mob/" + m.getName() + "/v2",
    //         m.getName() + "_v2_", 4, 6.f, 125.f);

    // 4) layout heroes row
    const float dispSize = 125.f, gapX = 40.f;
    float totalW = heroes.size() * dispSize + (heroes.size() - 1) * gapX;
    float startX = (w - totalW) * 0.5f;
    float posY = (h - dispSize - dispSize - gapX) * 0.5f; // leave room for mobs
    for (size_t i = 0; i < heroes.size(); i++)
        heroes[i]->setIdlePosition(startX + i * (dispSize + gapX), posY);

    // 5) layout mobs row below
    // float mobY = posY + dispSize + gapX;
    // float mobTotalW = mobs.size() * dispSize + (mobs.size() - 1) * gapX;
    // float mobStartX = (w - mobTotalW) * 0.5f;
    // std::vector<Unit *> mobPtrs;
    // for (auto &m : mobs)
    //     mobPtrs.push_back(&m);
    // for (size_t i = 0; i < mobPtrs.size(); i++)
    //     mobPtrs[i]->setIdlePosition(mobStartX + i * (dispSize + gapX), mobY);

    // 6) main loop
    sf::Clock clock;
    while (win.isOpen())
    {
        sf::Event e;
        while (win.pollEvent(e))
            if (e.type == sf::Event::Closed)
                win.close();

        float dt = clock.restart().asSeconds();
        for (auto c : heroes)
            c->updateIdle(dt);
        // for (auto m : mobPtrs)
        //     m->updateIdle(dt);

        win.clear();
        win.draw(bg);
        for (auto c : heroes)
            c->drawIdle(win);
        // for (auto m : mobPtrs)
        //     m->drawIdle(win);
        win.display();
    }

    return 0;
>>>>>>> e2dca92d1c26bbff2a40b94721c7eecab5968bea
}