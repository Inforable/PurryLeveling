// src/main_sfml.cpp
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include "gui/Dungeon_Choice_GUI.hpp"
#include "util/BlueprintManager.hpp"
#include "util/QuestManager.hpp"
#include "gui/LoadandSave_GUI.hpp"
#include "gui/Gacha.hpp"
#include "unit/character/Character.hpp"
#include "gui/CharacterChoiceGUI.hpp"
#include "util/QuestLoader.hpp"
#include "gui/ShopGUI.hpp"
#include "gui/SkillTreeGUI.hpp"
#include "mob/MobLoot.hpp"
#include "mob/MobLootManager.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <memory>

sf::Music menuMusic;

// Config Data
ItemDatabase globalItemDB;
Shop globalShop;
Inventory globalInv;
MobLootManager globalMobLootManager;

// Character Party
std::vector<std::unique_ptr<Character>> party;
std::unique_ptr<Character> partner_;

// PORT KE UNIT
std::vector<Unit *> party_;

// forward declarations
void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, MobLootManager &glbMl, int &qID, QuestManager &qm, std::vector<Unit *> &party_, std::unique_ptr<Character> &partner_, sf::Font &font);
void runShop(sf::RenderWindow &win, sf::Font &font);
void runTavern(sf::RenderWindow &win, QuestManager &qm, sf::Font &font, int &qID);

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
    sf::RenderWindow window({W, H}, "Phinal Phantasy LXIX");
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
    QuestManager qm(font, qID);

    // LOAD QUEST
    try
    {
        loadQuestsFromFile("data/quests/lists.json", qm);
    }
    catch (std::exception &e)
    {
        std::cerr << "Error loading quests: " << e.what() << "\n";
    }

    // Make 1st Quest Available
    Quest *q = qm.findQuest(1);
    if (q->getID() == 1)
        q->makeAvailable();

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
    
    globalMobLootManager.loadMobLoots(configPath + "/mobloot.txt");

    // DEBUG DEFAULT CONFIG
    globalItemDB.printItem();
    globalShop.printShop();
    globalInv.printInventory();
    if (menuMusic.openFromFile("assets/audios/menu_theme.ogg")) {
        menuMusic.setLoop(true);  // Loop continuously
        menuMusic.setVolume(40);  // Set to 40% volume (not too loud)
        menuMusic.play();
    }

    globalMobLootManager.printMobLoot();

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
        "ENTER DUNGEON", "SHOP", "TAVERN", "LOAD/SAVE", "GACHA", "SKILL TREE","EXIT"};
    while (window.isOpen())
    {
        window.setTitle("Phinal Phantasy LXIX");

        //
        // PROMPT PILIH CHARACTER DULU
        //
        // Prompt pilih karakter dulu, hanya jika party kosong
        if (party.empty())
        {
            std::string bgImage = "assets/images/background/character_choice.png";
            CharacterChoiceGUI choiceGUI(window, bgImage);
            std::unique_ptr<Character> chosen = choiceGUI.run();
            if (chosen)
            {
                party.push_back(std::move(chosen));
                party.back()->setInventory(&globalInv);

                if (!party.empty())
                {
                    Character *hero = party[0].get();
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

        // PORT KE UNIT
        party_.reserve(party.size());
        for (auto &uptr : party)
        {
            party_.push_back(uptr.get());
        }

        int choice = showMenu(window, bgSpr, font, menu);
        if (choice < 0 || choice == 6)
        {
            party_.clear();
            break;
        }
        switch (choice)
        {
        case 0:
            runDungeonChoice(window, globalInv, globalMobLootManager, qID, qm, party_, partner_, font);
            break;
        case 1: {
            Shop currentShop;
            currentShop.copyShop(globalShop);
            runShop(window, globalItemDB, currentShop, globalInv);
            break;
        }
        case 2:
            runTavern(window, qm, font, qID);
            break;
        case 3:
        {
            LoadandSaveGUI gui(configPath, globalItemDB, globalShop, party, /*globalInv,*/ window, font);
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
        case 5: // SKILL TREE
        {
            std::cout << "============= SKILL TREE DEBUG =============" << std::endl;
            
            if (!party.empty()) {
                std::cout << "Party has " << party.size() << " members" << std::endl;
                
                Character* character = party[0].get();
                std::cout << "Character: " << character->getName() << std::endl;
                
                std::cout << "Checking skill tree..." << std::endl;
                SkillTree* skillTree = character->getSkillTree();
                std::cout << "Skill tree pointer: " << (skillTree ? "Valid" : "NULL") << std::endl;
                
                if (skillTree) {
                    try {
                        std::cout << "Creating SkillTreeGUI..." << std::endl;
                        SkillTreeGUI skillTreeGUI(skillTree, character);
                        
                        std::cout << "Running SkillTreeGUI..." << std::endl;
                        skillTreeGUI.run(window);
                        
                        std::cout << "SkillTreeGUI closed normally" << std::endl;
                    }
                    catch (const std::exception& e) {
                        std::cerr << "EXCEPTION in SkillTreeGUI: " << e.what() << std::endl;
                    }
                    catch (...) {
                        std::cerr << "UNKNOWN EXCEPTION in SkillTreeGUI" << std::endl;
                    }
                }
                else {
                    std::cout << "Character has no skill tree, creating default..." << std::endl;
                    // You might want to create a default skill tree here if needed
                }
            }
            else {
                std::cout << "No character in party!" << std::endl;
                
                // Show an error message if no character is selected
                sf::Text errorText("No character in party!", font, 24);
                errorText.setFillColor(sf::Color::Red);
                errorText.setPosition(
                    (window.getSize().x - errorText.getGlobalBounds().width) / 2.f,
                    window.getSize().y / 2.f
                );
                
                window.clear();
                window.draw(bgSpr);
                window.draw(errorText);
                window.display();
                
                // Wait for a moment
                sf::sleep(sf::milliseconds(1000));
            }
            
            std::cout << "=========== END SKILL TREE DEBUG ===========" << std::endl;
            break;
        }
        default:
            break;
        }
        // reset view
        window.setView(window.getDefaultView());
    }

    return 0;
}