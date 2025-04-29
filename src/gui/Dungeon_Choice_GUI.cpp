// src/gui/Dungeon_Choice_GUI.cpp
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "gui/Dungeon_Choice_GUI.hpp"
#include "state/DungeonController.hpp"

static std::vector<ChamberBlueprint> m1Bp = {
    // ——— Perimeter ring of empties ———
    // left of entrance
    { -1,  0, 'R', 0, 0, false, false, false, true },
    // above entrance & drone
    {  0, -1, 'S', 0, 0, false, true,  false, false },
    {  1, -1, 'S', 0, 0, false, true,  false, false },
    // above combat
    {  2, -1, 'S', 0, 0, false, true,  false, false },
    // above beacon
    {  3, -1, 'S', 0, 0, false, true,  false, false },
    {  4, -1, 'S', 0, 0, false, true,  false, false },

    // below the path
    { -1,  1, 'S',   0, 0, true,  false, false, false },
    {  0,  1, 'S',   0, 0, true,  false, false, false },
    // echo fragment branch sits here (we’ll override it next)
    // other empties
    {  3,  1, 'S',   0, 0, true,  false, false, false },
    {  4,  1, 'S',   0, 0, true,  false, false, false },

    // ——— Main corridor & branches ———
    // Entrance
    {  0,  0, 'E',  0, 0, true, false, true,  true   },
    // Crashed drone event
    {  1,  0, 'E',   1000, 0, false, false, true,  true },
    // Combat
    {  2,  0, 'M',   0, 0,        false, false, true,  true },
    // Beacon / quest end
    {  3,  0, 'E',   3000, 0, false, false, true,  true },
    // Far right empty
    {  4,  0, 'S',   0, 0,        false, false, true,  false },

    // Echo fragment branch off combat
    {  2,  1, 'E',   5000, 0, true, false, false, false }
};

// forward declarations
void runRuins(sf::RenderWindow &window, char startRank);
void runRuins(sf::RenderWindow& window, std::vector<ChamberBlueprint>& ruinsBp);
void runForests(sf::RenderWindow &);
void runTundra(sf::RenderWindow &);

// pick a rank, horizontal layout + same bg, return rank or "" on Back/close
static std::string runRankChoice(sf::RenderWindow &window)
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
    std::vector<std::string> ranks = {"E", "D", "C", "B", "A", "S"};
    sf::Font font;
    font.loadFromFile("assets/fonts/Silver.ttf");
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
        // draw Back
        back.setFillColor(sel == (int)texts.size()
                              ? sf::Color::Yellow
                              : sf::Color::White);
        window.draw(back);
        window.display();
    }
    return "";
}

void runDungeonChoice(sf::RenderWindow &window)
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

    // font + theme items
    sf::Font font;
    font.loadFromFile("assets/fonts/Silver.ttf");
    std::vector<std::string> themes = {"Quest", "Ruins", "Forests", "Tundra", "Back"};
    std::vector<sf::Text> texts;
    for (auto &s : themes)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(sf::Color::White);
        texts.push_back(t);
    }
    for (size_t i = 0; i < texts.size(); ++i)
    {
        float x = (winSz.x - texts[i].getGlobalBounds().width) * .5f;
        float y = 150 + i * 100;
        texts[i].setPosition(x, y);
    }

    int sel = 0;
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return;
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Up)
                    sel = (sel + themes.size() - 1) % themes.size();
                if (ev.key.code == sf::Keyboard::Down)
                    sel = (sel + 1) % themes.size();
                if (ev.key.code == sf::Keyboard::Enter)
                {
                    if (sel == (int)themes.size() - 1)
                        return; // Back
                    if (sel == 0)
                        runRuins(window, m1Bp);
                    else {
                    // choose rank
                    std::string rankStr = runRankChoice(window);
                    if (rankStr.empty())
                        break;              // user backed out
                    char rank = rankStr[0]; // take first character
                    std::cout << "Theme=" << themes[sel] << "  Rank=" << rank << "\n";
                    // dispatch
                    std::string mapFile;
                    if (sel == 1)
                        runRuins(window, rank);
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
            texts[i].setFillColor(i == sel ? sf::Color::Yellow : sf::Color::White);
            window.draw(texts[i]);
        }
        window.display();
    }
}