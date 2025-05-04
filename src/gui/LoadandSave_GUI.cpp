// src/gui/LoadandSave_GUI.cpp
#include "gui/LoadandSave_GUI.hpp"
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include <SFML/Window/Clipboard.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>

LoadandSaveGUI::LoadandSaveGUI(std::string &sharedConfigPath,
                               ItemDatabase &db,
                               Shop &shop,
                               /*Inventory &inv,*/
                               std::vector<unique_ptr<Character>> &chara,
                               sf::RenderWindow &win,
                               sf::Font& font_)
    : configPath_(sharedConfigPath), db_(db), shop_(shop), /*inv_(inv),*/ win(win), char_(chara), selected_(LoadConfig), font_(font_) // initialize your selection
{
    const unsigned W = win.getSize().x;
    const unsigned H = win.getSize().y;
    const float centerY = H * 0.5f;

    // 1) BUILD your buttons_ vector
    buttons_.clear();
    const std::vector<std::string> labels = {"LOAD", "SAVE", "BACK"};
    buttons_.reserve(labels.size());
    for (auto &text : labels)
    {
        sf::Text t(text, font_, 48);
        t.setFillColor(sf::Color::White);
        buttons_.push_back(t);
    }

    // 2) TITLE
    title_.setFont(font_);
    title_.setString("LOAD / SAVE");
    title_.setCharacterSize(64);
    {
        auto b = title_.getGlobalBounds();
        float x = (W - b.width) * 0.5f;
        float y = centerY - 125.f;
        title_.setPosition(x, y);
    }

    // 3) INFO
    info_.setFont(font_);
    info_.setCharacterSize(24);
    updateInfo();
    {
        auto b = info_.getGlobalBounds();
        float x = (W - b.width) * 0.5f;
        float y = centerY - 50.f;
        info_.setPosition(x, y);
    }

    // 4) TEXTBOX (manual tweak)
    pathInput_.setFont(font_);
    pathInput_.setText(configPath_);
    pathInput_.setPosition({W * 0.5f - 175.f, centerY});

    // 5) POSITION the buttons you just created
    const float spacing = 40.f;
    for (size_t i = 0; i < buttons_.size(); ++i)
    {
        auto &btn = buttons_[i];
        auto b = btn.getGlobalBounds();
        float x = (W - b.width) * 0.5f;
        float y = centerY + 25.f + i * spacing;
        btn.setPosition(x, y);
    }
}

void LoadandSaveGUI::updateInfo()
{
    std::ostringstream ss;
    ss << "Config folder: "
       << (configPath_.empty() ? "<none>" : configPath_);
    info_.setString(ss.str());
}

void LoadandSaveGUI::actionLoad()
{
    // start manual path entry
    editingPath_ = true;
    pathInput_.setText("");
}

void LoadandSaveGUI::actionSave()
{
    if (configPath_.empty())
        return;
    std::ofstream out1(configPath_ + "/backpack.txt");
    (char_[0]->getInventory())->saveBackpack(out1);
    std::ofstream out2(configPath_ + "/equipment1.txt");
    (char_[0]->getInventory())->saveEquipment(out2);
    std::ofstream out3(configPath_ + "/equipment2.txt");
    (char_[1]->getInventory())->saveEquipment(out3);
    std::ofstream out4(configPath_ + "/item.txt");

    std::ofstream st1(configPath_ + "/skilltree1.txt");
    (char_[0]->getSkillTree())->SaveSkillTree(st1);
    std::ofstream st2(configPath_ + "/skilltree2.txt");
    (char_[1]->getSkillTree())->SaveSkillTree(st2);

    updateInfo();
}

void LoadandSaveGUI::run(sf::RenderWindow &window)
{
    // load background as before…
    auto ws = window.getSize();
    float W = float(ws.x), H = float(ws.y);
    if (bgTex_.loadFromFile("assets/images/background/main-menu-bg.png"))
    {
        bgSpr_.setTexture(bgTex_);
        auto imgSz = bgTex_.getSize();
        float scale = std::max(W / imgSz.x, H / imgSz.y);
        bgSpr_.setScale(scale, scale);
        bgSpr_.setPosition((W - imgSz.x * scale) * .5f, (H - imgSz.y * scale) * .5f);
    }

    bool running = true;
    while (running && window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            // If we’re editing the path, only feed the textbox:
            if (editingPath_)
            {
                // Paste on Ctrl+V
                if (ev.type == sf::Event::KeyPressed && ev.key.control && ev.key.code == sf::Keyboard::V)
                {
                    auto clip = sf::Clipboard::getString().toAnsiString();
                    pathInput_.setText(clip);
                    continue;
                }
                // Backspace / regular characters:
                if (ev.type == sf::Event::TextEntered)
                    pathInput_.typedOn(ev);

                // Enter to finish:
                if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Enter)
                {
                    // stop editing
                    editingPath_ = false;
                    pathInput_.setSelected(false);

                    if (selected_ == LoadConfig)
                    {
                        // apply new config path
                        configPath_ = pathInput_.getText();
                        // perform load
                        db_.loadItem(configPath_ + "/item.txt");
                        shop_.loadShop(configPath_ + "/shop.txt");
                        {
                            std::ifstream in1(configPath_ + "/backpack.txt");
                            (char_[0]->getInventory())->loadBackpack(in1, db_);
                        }
                        {
                            std::ifstream in2(configPath_ + "/equipment1.txt");
                            (char_[0]->getInventory())->loadEquipment(in2, db_);
                        }
                        {
                            std::ifstream in3(configPath_ + "/equipment2.txt");
                            (char_[1]->getInventory())->loadEquipment(in3, db_);
                        }
                        {
                            std::ifstream inst1(configPath_ + "/skilltree1.txt");
                            (char_[0]->getSkillTree())->LoadSkillTree(inst1);
                        }
                        {
                            std::ifstream inst2(configPath_ + "/skilltree2.txt");
                            (char_[1]->getSkillTree())->LoadSkillTree(inst2);
                        }
                        
                        updateInfo();
                    }
                    else if (selected_ == SaveConfig)
                    {
                        // get a separate folder to save into
                        std::string saveFolder = pathInput_.getText();
                        std::filesystem::create_directories(saveFolder);
                        {
                            std::ofstream out1(saveFolder + "/backpack.txt");
                            (char_[0]->getInventory())->saveBackpack(out1);
                        }
                        {
                            std::ofstream out2(saveFolder + "/equipment1.txt");
                            (char_[0]->getInventory())->saveEquipment(out2);
                        }
                        {
                            std::ofstream out3(saveFolder + "/equipment2.txt");
                            (char_[1]->getInventory())->saveEquipment(out3);
                        }
                        {
                            std::ofstream st1(configPath_ + "/skilltree1.txt");
                            (char_[0]->getSkillTree())->SaveSkillTree(st1);
                        }
                        {
                            std::ofstream st2(configPath_ + "/skilltree2.txt");
                            (char_[1]->getSkillTree())->SaveSkillTree(st2);
                        }
                        info_.setString("Saved to: " + saveFolder);
                    }
                }
                continue;
            }

            // Normal menu navigation:
            if (ev.type == sf::Event::Closed)
            {
                window.close();
                return;
            }
            if (ev.type == sf::Event::KeyPressed)
            {
                if (ev.key.code == sf::Keyboard::Up)
                    selected_ = (selected_ + 3 - 1) % 3;
                else if (ev.key.code == sf::Keyboard::Down)
                    selected_ = (selected_ + 1) % 3;
                else if (ev.key.code == sf::Keyboard::Enter)
                {
                    switch (selected_)
                    {
                    case LoadConfig:
                        editingPath_ = true;
                        pathInput_.clear();
                        pathInput_.setSelected(true);
                        break;

                    case SaveConfig:
                        // always prompt for target folder (relative to your exe root)
                        editingPath_ = true;
                        pathInput_.clear();
                        pathInput_.setText("./"); // start in root
                        pathInput_.setSelected(true);
                        break;

                    case Back:
                        running = false;
                        break;
                    }
                }
            }
        }

        // DRAW:
        window.clear();
        window.draw(bgSpr_);
        window.draw(title_);
        window.draw(info_);
        if (editingPath_)
        {
            // draw the flashing cursor textbox
            pathInput_.drawTo(window);
        }
        else
        {
            for (int i = 0; i < 3; ++i)
            {
                buttons_[i].setFillColor(i == selected_
                                             ? sf::Color::Yellow
                                             : sf::Color::White);
                window.draw(buttons_[i]);
            }
        }
        window.display();
    }
}