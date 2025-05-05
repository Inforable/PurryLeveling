// src/gui/Dungeon_Choice_GUI.cpp
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "gui/Dungeon_Choice_GUI.hpp"
#include "util/BlueprintManager.hpp"
#include "state/DungeonController.hpp"

static const sf::Color Grey {128,128,128,255};
// pick a rank, horizontal layout + same bg, return rank or "" on Back/close
static std::string runRankChoice(sf::RenderWindow &window, Inventory &inv, sf::Font& font)
{
    window.setTitle("Select Difficulty Rank");

    // background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/background/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    auto winSz = window.getSize();
    auto imgSz = bgTex.getSize();
    float scale = std::max(winSz.x / (float)imgSz.x, winSz.y / (float)imgSz.y);
    bg.setScale(scale, scale);
    bg.setPosition((winSz.x - imgSz.x * scale) * .5f,
                   (winSz.y - imgSz.y * scale) * .5f);

    // ranks
    std::vector<std::string> ranks = {"Special", "E", "D", "C", "B", "A", "S"};
    std::vector<sf::Text> texts;
    for (auto &s : ranks)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(s == "S" ? sf::Color::Red : sf::Color::White);
        texts.push_back(t);
    }
    // Back button
    sf::Text back("Back", font, 36);
    back.setFillColor(sf::Color::White);

    // horizontal layout: center the strip
    float totalW = 0;
    for (auto &t : texts)
        totalW += t.getGlobalBounds().width;
    float padding = 20.f;
    totalW += padding * (texts.size() - 1);
    float startX = (winSz.x - totalW) * .5f;
    float y1 = 200.f;
    float x = startX;
    for (auto &t : texts)
    {
        t.setPosition(x, y1);
        x += t.getGlobalBounds().width + padding;
    }
    // place Back below
    float y2 = y1 + 100.f;
    float bx = (winSz.x - back.getGlobalBounds().width) * .5f;
    back.setPosition(bx, y2);

    int sel = 0; // 0..texts.size() for ranks, last index=Back
    int count = texts.size() + 1;

    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return "";
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Left)
                    sel = (sel + count - 1) % count;
                if (ev.key.code == sf::Keyboard::Right)
                    sel = (sel + 1) % count;
                if (ev.key.code == sf::Keyboard::Enter)
                {
                    if (sel == (int)texts.size()) // Back
                        return "";
                    return ranks[sel];
                }
            }
        }

        window.clear();
        window.draw(bg);
        // draw ranks
        for (int i = 0; i < (int)texts.size(); ++i)
        {
            texts[i].setFillColor(
                i == sel ? (ranks[i] == "S" ? sf::Color::Red : sf::Color::Yellow)
                         : sf::Color::White);
            window.draw(texts[i]);
        }

        for (int i = 0; i < (int)texts.size(); ++i)
        {
            texts[i].setFillColor(
                i == sel ? (ranks[i] == "Special" ? sf::Color::Black : sf::Color::Yellow)
                         : sf::Color::White);
            window.draw(texts[i]);
        }
        // draw Back
        back.setFillColor(sel == (int)texts.size()
                              ? sf::Color::Yellow
                              : sf::Color::White);
        window.draw(back);
        window.display();
    }
    return "";
}

void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, MobLootManager &glbMl, int &qID, QuestManager &qm, std::vector<Unit *> &party_, std::unique_ptr<Character>& partner_, sf::Font& font)
{
    window.setTitle("Select a Dungeon Theme");
    // load & cover‑fit background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/background/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    auto winSz = window.getSize();
    auto imgSz = bgTex.getSize();
    float scale = std::max(winSz.x / (float)imgSz.x, winSz.y / (float)imgSz.y);
    bg.setScale(scale, scale);
    bg.setPosition((winSz.x - imgSz.x * scale) * .5f,
                   (winSz.y - imgSz.y * scale) * .5f);

    // load bp
    std::vector<ChamberBlueprint> m1Bp;
    bool questMode = false;
    if (qID > 0)
    {
        m1Bp = BlueprintManager::instance().getBlueprint(qID);
        questMode = true;
    }

    // font + theme items
    std::vector<std::string> themes = {"Quest", "Ruins", "Forests", "Tundra", "Back"};
    std::vector<sf::Text> texts;
    for (auto &s : themes)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(s == "Quest" ? Grey : sf::Color::White);
        texts.push_back(t);
    }
    for (size_t i = 0; i < texts.size(); ++i)
    {
        float x = (winSz.x - texts[i].getGlobalBounds().width) * .5f;
        float y = 150 + i * 100;
        texts[i].setPosition(x, y);
    }

    int sel = (questMode) ? 0 : 1;
    int minSel = questMode ? 0 : 1;
    int maxSel = questMode ? themes.size() - 1 : 4;
    int range = maxSel - minSel + 1;
    while (window.isOpen())
    {
        sf::Event ev;
        if (qID < 1) 
        {
            questMode = false;
            range = 4;
            minSel = 1;
        }
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return;
            if (ev.type == sf::Event::KeyPressed)
            {
                int delta = 0;
                if (ev.key.code == sf::Keyboard::Up)
                    delta = -1;
                if (ev.key.code == sf::Keyboard::Down)
                    delta = +1;
                if (delta != 0)
                    sel = ((sel - minSel + delta + range) % range) + minSel;
                if (ev.key.code == sf::Keyboard::Enter)
                {
                    if (sel == (int)themes.size() - 1)
                        return; // Back
                    if (sel == 0 && questMode)
                    {
                        Floor fixedFloor(1, 'C', m1Bp);
                        DungeonController dc(window,
                                             std::move(fixedFloor),
                                             m1Bp,
                                             "assets/map/ruins/template_21x15.tmx",
                                             inv, qm, party_, partner_, glbMl, font);
                        dc.run();
                    }
                    else
                    {
                        // choose rank
                        std::string rankStr = runRankChoice(window, inv, font);
                        if (rankStr.empty())
                            break;                   // user backed out
                        char startRank = (rankStr == "Special") ? 'X' : rankStr[0]; // take first character
                        std::cout << "Theme=" << themes[sel] << "  Rank=" << startRank << "\n";
                        // dispatch
                        std::string mapFile;
                        if (sel == 1)
                        {
                            DungeonController dc(window, startRank,
                                                 "assets/map/ruins/template_21x15.tmx",
                                                 inv, qm, party_, partner_, glbMl, font);
                            dc.run();
                        }
                        // else if (sel == 2)
                        // runForests(window, rank);
                        // else if (sel == 3)
                        // runTundra(window, rank);
                    }
                    window.setView(window.getDefaultView());
                }
            }
        }
        window.clear();
        window.draw(bg);
        for (size_t i = 0; i < texts.size(); ++i)
        {
            sf::Color c = (i == sel)
                ? sf::Color::Yellow
                : (!questMode && i == 0
                    ? Grey
                    : sf::Color::White);
    
            texts[i].setFillColor(c);
            window.draw(texts[i]);
        }
        window.display();
    }
}