// src/gui/Dungeon_Choice_GUI.cpp
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include "gui/Dungeon_Choice_GUI.hpp"
#include "util/BlueprintManager.hpp"
#include "state/DungeonController.hpp"

static const sf::Color Grey{128, 128, 128, 255};

// Helper: map dungeon rank to price.
int getDungeonPrice(const std::string &rank)
{
    static const std::unordered_map<std::string, int> priceMap = {
        {"Special", 0},
        {"E", 0},
        {"D", 0},
        {"C", 150},
        {"B", 300},
        {"A", 500},
        {"S", 1000}};
    auto it = priceMap.find(rank);
    return (it != priceMap.end()) ? it->second : 0;
}

// pick a rank, horizontal layout + same bg, return rank or "" on Back/close
static std::string runRankChoice(sf::RenderWindow &window, Inventory &inv, sf::Font &font, std::vector<Unit *> &party_)
{
    window.setTitle("Select Difficulty Rank");

    // background
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/main-menu-bg.png"))
        std::cerr << "Cannot load background image!\n";
    sf::Sprite bg(bgTex);
    auto winSz = window.getSize();
    auto imgSz = bgTex.getSize();
    float scale = std::max(winSz.x / (float)imgSz.x, winSz.y / (float)imgSz.y);
    bg.setScale(scale, scale);
    bg.setPosition((winSz.x - imgSz.x * scale) * 0.5f,
                   (winSz.y - imgSz.y * scale) * 0.5f);

    // Define vertical order: Special on top, then S, then remaining in between, ending with E.
    std::vector<std::string> ranks = {"Special", "S", "A", "B", "C", "D", "E"};

    // Create text objects for each rank, appending its price.
    std::vector<sf::Text> texts;
    for (auto &r : ranks)
    {
        int price = getDungeonPrice(r);
        std::string line = r + " ($" + std::to_string(price) + ")";
        sf::Text t(line, font, 48);
        // For example, highlight "S" in Red, others White (you can modify as needed)
        t.setFillColor(r == "S" ? sf::Color::Red : sf::Color::White);
        texts.push_back(t);
    }

    // Also create a Back button
    sf::Text back("Back", font, 36);
    back.setFillColor(sf::Color::White);

    // Vertical layout: center horizontally, stack vertically.
    float spacing = 60.f; // vertical gap between items
    float totalHeight = texts.size() * spacing;
    // Start Y so that the texts are vertically centered near the top (adjust as desired)
    float startY = 150.f;
    for (size_t i = 0; i < texts.size(); ++i)
    {
        // Center horizontally
        float textWidth = texts[i].getGlobalBounds().width;
        float x = (winSz.x - textWidth) * 0.5f;
        float y = startY + i * spacing;
        texts[i].setPosition(x, y);
    }
    // Position Back button below the list
    float backY = startY + texts.size() * spacing + 40.f;
    float backX = (winSz.x - back.getGlobalBounds().width) * 0.5f;
    back.setPosition(backX, backY);

    int sel = 0; // 0 .. texts.size() for ranks, last index is Back.
    int count = texts.size() + 1;

    // Main loop for rank choice
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
                return "";
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Up)
                    sel = (sel + count - 1) % count;
                if (ev.key.code == sf::Keyboard::Down)
                    sel = (sel + 1) % count;
                if (ev.key.code == sf::Keyboard::Enter)
                {
                    if (sel == (int)texts.size()) // Back was selected
                        return "";
                    return ranks[sel];
                }
            }
        }

        window.clear();
        window.draw(bg);
        // Draw rank texts
        for (int i = 0; i < (int)texts.size(); ++i)
        {
            // Highlight selected item: if selecting, change color to Yellow (except "S" remains Red if selected)
            if (i == sel)
            {
                texts[i].setFillColor(ranks[i] == "S" ? sf::Color::Red : sf::Color::Yellow);
            }
            else
                texts[i].setFillColor(sf::Color::White);
            window.draw(texts[i]);
        }
        // Draw Back button with highlight if selected.
        back.setFillColor(sel == (int)texts.size() ? sf::Color::Yellow : sf::Color::White);
        window.draw(back);

        window.display();
    }
    return "";
}

void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, MobLootManager &glbMl, int &qID, QuestManager &qm, std::vector<Unit *> &party_, std::unique_ptr<Character>& partner_, sf::Font& font)
{
    window.setTitle("Select a Dungeon Theme");
    // load & cover-fit background
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/main-menu-bg.png"))
        std::cerr << "Failed to load background image.\n";
    sf::Sprite bg(bgTex);
    auto winSz = window.getSize();
    auto imgSz = bgTex.getSize();
    float scale = std::max(winSz.x / (float)imgSz.x, winSz.y / (float)imgSz.y);
    bg.setScale(scale, scale);
    bg.setPosition((winSz.x - imgSz.x * scale) * .5f,
                   (winSz.y - imgSz.y * scale) * .5f);

    // load chamber blueprint if in quest mode
    std::vector<ChamberBlueprint> m1Bp;
    bool questMode = false;
    if (qID > 0)
    {
        m1Bp = BlueprintManager::instance().getBlueprint(qID);
        questMode = true;
    }

    // Define themes; if not quest mode, ignore Quest and show alternatives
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

    // Main loop for dungeon choice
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
                        DungeonController dc(window, std::move(fixedFloor), m1Bp,
                                             "assets/map/ruins/template_21x15.tmx",
                                             inv, qm, party_, partner_, glbMl, font);
                        dc.run();
                    }
                    else
                    {
                        // choose rank before dispatching
                        std::string rankStr = runRankChoice(window, inv, font, party_);
                        char startRank = (rankStr == "Special") ? 'X' : rankStr[0];
                        if (rankStr.empty())
                        {
                            break; // user backed out
                        }

                        int cost = getDungeonPrice(rankStr);
                        // Check if character has enough gold
                        int playerGold = static_cast<Character *>(party_.front())->getGold();
                        if (playerGold < cost)
                        {
                            // Show insufficient gold warning
                            sf::Text warning("Insufficient Gold!", font, 48);
                            std::cout << "Initial Gold: " << static_cast<Character *>(party_.front())->getGold() << std::endl;
                            warning.setFillColor(sf::Color::Red);
                            warning.setPosition((winSz.x - warning.getGlobalBounds().width) / 2.f,
                                                (winSz.y - warning.getGlobalBounds().height) / 2.f);

                            sf::Clock clock; // Start the clock

                            // Keep the warning on screen for 2 seconds
                            while (clock.getElapsedTime().asSeconds() < 2.f)
                            {
                                window.clear(); // Clear the window to redraw everything
                                window.draw(bg);
                                window.draw(warning); // Draw the warning message
                                window.display();     // Display the content

                                sf::Event ev;
                                while (window.pollEvent(ev))
                                {
                                    if (ev.type == sf::Event::Closed)
                                        return; // Exit the game if the window is closed
                                }
                            }
                            continue; // Skip the dungeon entry logic and allow the player to select a different rank
                        }
                        else
                        {
                            std::cout << "Initial Gold: " << static_cast<Character *>(party_.front())->getGold() << std::endl;
                            static_cast<Character *>(party_.front())->spendGold(cost);
                            std::cout << "Remaining Gold: "<< static_cast<Character *>(party_.front())->getGold() << std::endl;
                            DungeonController dc(window, startRank,
                                                 "assets/map/ruins/template_21x15.tmx",
                                                 inv, qm, party_, partner_, glbMl, font);
                            dc.run();
                        }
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
                              : (!questMode && i == 0 ? Grey : sf::Color::White);
            texts[i].setFillColor(c);
            window.draw(texts[i]);
        }
        window.display();
    }
}
