// src/main_sfml.cpp
#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include "gui/Dungeon_Choice_GUI.hpp"
#include "util/BlueprintManager.hpp"
#include "util/QuestManager.hpp"
#include "gui/LoadandSave_GUI.hpp"
#include "gui/Gacha.hpp"
#include "unit/character/Character.hpp"
#include "gui/CharacterChoiceGUI.hpp"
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
void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, int qID, QuestManager &qm, sf::Font& font);
void runShop(sf::RenderWindow &win, sf::Font& font);
int runTavern(sf::RenderWindow &win, QuestManager &qm, sf::Font& font);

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

    //
    // LOAD FONT
    //
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf");

    // QUEST ID
    int qID = 0;

    // Quest Manager
    QuestManager qm(font);

    // LOAD QUEST TODO: MAKE LOADER
    qm.addQuest(Quest(1, "Chapter 1 - Dropzone Alpha", "Forest", 1,
                      "Investigate the landing site and locate the missing Warden recon squad.",
                      {"Investigate Drone", "Defeat the Enemies", "Find Signal Beacon"},
                      {"500 XP", "Rusty Sword"}));
    qm.addQuest(Quest(2, "Chapter 2 - Whispers in the Roots", "Forest", 5,
                      "Follow anomalous readings deeper into the forest.",
                      {"Investigate the Relic", "Defeat the Guardians", "Investigate Signal Source", "Defeat Selene"},
                      {"750 XP", "80 Gold"}));
    qm.addQuest(Quest(3, "Chapter 3 - The Dreaming Tree", "Forest", 10,
                      "Explore the overgrown ruin emitting a strange pulse.",
                      {"Interact with the Relic", "Defeat the Guardians", "Investigate the Anomaly", "Defeat Root's Warden"},
                      {"1000 XP", "120 Gold"}));
    qm.addQuest(Quest(4, "Chapter 4 - The Warden's Fall", "Tundra", 15,
                      "Track the beacon from Commander Elan's last transmission.",
                      {"Find the Distress Signal", "Defeat Elan"},
                      {"1500 XP", "160 Gold"}));
    qm.addQuest(Quest(5, "Chapter 5 - Root of Contagion", "Ruins", 20,
                      "Enter the sealed sector guarded by ancient energy.",
                      {"Reach the Nexus Vault", "Defeat the Guardians", "???"},
                      {"2250 XP", "250 Gold"}));
    qm.addQuest(Quest(6, "Chapter 6 - Shattered Light", "Ruins", 30,
                      "Confront the source of the corruption signal.",
                      {"Reach The Maw and Seal It", "Defeat Lars", "Seal the Maw"},
                      {"3000 XP", "1000 Gold"}));

    //
    // LOAD DEFAULT CONFIG
    //
    std::string configPath;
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

    // Instantiate BP
    BlueprintManager::instance().loadAll();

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
        window.setTitle("ZZZ");

        //
        // PROMPT PILIH CHARACTER DULU
        //
        // Prompt pilih karakter dulu, hanya jika party kosong
        if (party_.empty())
        {
            std::string bgImage = "assets/images/background/character_choice.png";
            CharacterChoiceGUI choiceGUI(window, bgImage);
            std::unique_ptr<Character> chosen = choiceGUI.run();
            if (chosen)
            {
                party_.push_back(std::move(chosen));

                if (!party_.empty())
                {
                    Character *hero = party_[0].get();
                    std::cout << "Hero selected: " << hero->getName() << "\n";
                }
            }
            else
            {
                // prevent segfault by checking nullptr
                std::cerr << "Character selection cancelled.\n";
                continue;
            }
        }

        int choice = showMenu(window, bgSpr, font, menu);
        if (choice < 0 || choice == 5)
        {
            party_.clear();
            break;
        }
        switch (choice)
        {
        case 0:
            runDungeonChoice(window, globalInv, qID, qm, party_, font);
            break;
        case 1:
            runShop(window, font);
            break;
        case 2:
            qID = runTavern(window, qm, font);
            break;
        case 3:
        {
            LoadandSaveGUI gui(configPath, globalItemDB, globalShop, globalInv, window, font);
            gui.run(window);
            // globalInv.printInventory();
            // globalShop.printShop();
            // globalItemDB.printItem();
        }
        break;
        case 4:
        {
            GachaAnimation gacha(window, font);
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