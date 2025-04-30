// src/gui/tavern.cpp
#include <SFML/Graphics.hpp>
#include <iostream>
#include "util/QuestManager.hpp"

// Called from main_sfml.cpp when user picks "TAVERN"
int runTavern(sf::RenderWindow &window)
{
    window.setTitle("Tavern");

    QuestManager qm;
    
    int selectedQuest = 0;
    qm.setOnQuestSelected([&](int qid){
        selectedQuest = qid;
        // force exit immediately
        // window.close();
        });

    // 1) Load placeholder image
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/tavern_placeholder.png"))
    {
        std::cerr << "Failed to load tavern placeholder\n";
        return selectedQuest;
    }
    sf::Sprite bg(bgTex);

    // 2) Cover‐fit to window size
    auto winSz = window.getSize();
    auto imgSz = bgTex.getSize();
    float sx = float(winSz.x) / imgSz.x;
    float sy = float(winSz.y) / imgSz.y;
    float scale = std::max(sx, sy);
    bg.setScale(scale, scale);
    float px = (winSz.x - imgSz.x * scale) * 0.5f;
    float py = (winSz.y - imgSz.y * scale) * 0.5f;
    bg.setPosition(px, py);

    // 3) Back button
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
    {
        std::cerr << "Failed to load font, using default\n";
    }
    sf::Text back("< Back", font, 24);
    back.setFillColor(sf::Color::White);
    back.setPosition(10.f, 10.f);

    // 4) Setup Quest Manager
    qm.addQuest( Quest(1, "Chapter 1 - Dropzone Alpha",       "Forest", 1,
        "Investigate the landing site and locate the missing Warden recon squad.",
        {"Investigate Drone", "Defeat the Enemies", "Find Signal Beacon"},
        {"500 XP", "Rusty Sword"}) );
    qm.addQuest( Quest(2, "Chapter 2 - Whispers in the Roots",        "Forest",    5,
        "Follow anomalous readings deeper into the forest.",
        {"Investigate the Relic", "Defeat the Guardians", "Investigate Signal Source", "Defeat Selene"},
        {"750 XP", "80 Gold"}) );
    qm.addQuest( Quest(3, "Chapter 3 - The Dreaming Tree",        "Forest",    10,
        "Explore the overgrown ruin emitting a strange pulse.",
        {"Interact with the Relic", "Defeat the Guardians", "Investigate the Anomaly", "Defeat Root's Warden"},
        {"1000 XP", "120 Gold"}) );
    qm.addQuest( Quest(4, "Chapter 4 - The Warden's Fall",        "Tundra",    15,
        "Track the beacon from Commander Elan's last transmission.",
        {"Find the Distress Signal", "Defeat Elan"},
        {"1500 XP", "160 Gold"}) );
    qm.addQuest( Quest(5, "Chapter 5 - Root of Contagion",        "Ruins",    20,
        "Enter the sealed sector guarded by ancient energy.",
        {"Reach the Nexus Vault", "Defeat the Guardians", "???"},
        {"2250 XP", "250 Gold"}) );   
    qm.addQuest( Quest(6, "Chapter 6 - Shattered Light",        "Ruins",    30,
        "Confront the source of the corruption signal.",
        {"Reach The Maw and Seal It", "Defeat Lars", "Seal the Maw"},
        {"3000 XP", "1000 Gold"}) );     

    // 5) Event loop
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return selectedQuest; // go back to menu

            if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f pos = window.mapPixelToCoords(
                    {e.mouseButton.x, e.mouseButton.y});
                if (back.getGlobalBounds().contains(pos))
                    return selectedQuest; // back to menu
            }

            qm.handleInput(e, window);
        }

        qm.update(window);
        // 5) Draw
        window.clear();
        window.draw(bg);
        window.draw(back);
        qm.draw(window);
        window.display();
    }

    return selectedQuest;
}