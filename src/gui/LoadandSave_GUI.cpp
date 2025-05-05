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
                               std::vector<std::unique_ptr<Character>> &chara,
                               sf::RenderWindow &win,
                               sf::Font &font_)
    : configPath_(sharedConfigPath), db_(db), shop_(shop), win(win), char_(chara), selected_(LoadConfig), font_(font_)
{
    const unsigned W = win.getSize().x;
    const unsigned H = win.getSize().y;
    const float centerY = H * 0.5f;

    buttons_.clear();
    const std::vector<std::string> labels = {"LOAD", "SAVE", "BACK"};
    buttons_.reserve(labels.size());
    for (auto &text : labels)
    {
        sf::Text t(text, font_, 48);
        t.setFillColor(sf::Color::White);
        buttons_.push_back(t);
    }

    title_.setFont(font_);
    title_.setString("LOAD / SAVE");
    title_.setCharacterSize(64);
    {
        auto b = title_.getGlobalBounds();
        float x = (W - b.width) * 0.5f;
        float y = centerY - 125.f;
        title_.setPosition(x, y);
    }

    info_.setFont(font_);
    info_.setCharacterSize(24);
    updateInfo();
    {
        auto b = info_.getGlobalBounds();
        float x = (W - b.width) * 0.5f;
        float y = centerY - 50.f;
        info_.setPosition(x, y);
    }

    pathInput_.setFont(font_);
    pathInput_.setText(configPath_);
    pathInput_.setPosition({W * 0.5f - 175.f, centerY});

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
    char_[0]->getInventory()->saveBackpack(out1);

    std::ofstream out2(configPath_ + "/equipment1.txt");
    char_[0]->getInventory()->saveEquipment(out2);

    if (char_.size() > 1) {
        std::ofstream out3(configPath_ + "/equipment2.txt");
        char_[1]->getInventory()->saveEquipment(out3);

        std::ofstream st2(configPath_ + "/skilltree2.txt");
        char_[1]->getSkillTree()->SaveSkillTree(st2);
    }

    std::ofstream st1(configPath_ + "/skilltree1.txt");
    char_[0]->getSkillTree()->SaveSkillTree(st1);

    updateInfo();
}

void LoadandSaveGUI::run(sf::RenderWindow &window)
{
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
            if (editingPath_)
            {
                if (ev.type == sf::Event::KeyPressed && ev.key.control && ev.key.code == sf::Keyboard::V)
                {
                    auto clip = sf::Clipboard::getString().toAnsiString();
                    pathInput_.setText(clip);
                    continue;
                }
                if (ev.type == sf::Event::TextEntered)
                    pathInput_.typedOn(ev);

                if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Enter)
                {
                    editingPath_ = false;
                    pathInput_.setSelected(false);

                    configPath_ = pathInput_.getText();

                    if (selected_ == LoadConfig)
                    {
                        db_.loadItem(configPath_ + "/item.txt");
                        shop_.loadShop(configPath_ + "/shop.txt");

                        {
                            std::ifstream in1(configPath_ + "/backpack.txt");
                            if (in1.is_open())
                                char_[0]->getInventory()->loadBackpack(in1, db_);
                        }

                        {
                            std::ifstream in2(configPath_ + "/equipment.txt");
                            if (in2.is_open())
                                char_[0]->getInventory()->loadEquipment(in2, db_);
                        }

                        {
                            std::ifstream inst1(configPath_ + "/skilltree1.txt");
                            if (inst1.is_open())
                                char_[0]->getSkillTree()->LoadSkillTree(inst1);
                        }

                        if (char_.size() > 1)
                        {
                            std::ifstream inst2(configPath_ + "/skilltree2.txt");
                            if (inst2.is_open())
                                char_[1]->getSkillTree()->LoadSkillTree(inst2);
                        }

                        {
                            std::ifstream charIn(configPath_ + "/character.txt");
                            if (charIn.is_open()) {
                                Character::loadCharacters(char_, configPath_ + "/character.txt");
                            }
                        }

                        updateInfo();
                    }
                    else if (selected_ == SaveConfig)
                    {
                        std::string saveFolder = configPath_;
                        std::filesystem::create_directories(saveFolder);

                        {
                            std::ofstream out1(saveFolder + "/backpack.txt");
                            char_[0]->getInventory()->saveBackpack(out1);
                        }
                        {
                            std::ofstream out2(saveFolder + "/equipment.txt");
                            char_[0]->getInventory()->saveEquipment(out2);
                        }
                        {
                            std::ofstream st1(saveFolder + "/skilltree1.txt");
                            char_[0]->getSkillTree()->SaveSkillTree(st1);
                        }
                        {
                            std::ofstream itemOut(saveFolder + "/item.txt");
                            ItemDatabase::saveItem(itemOut);
                        }
                        {
                            std::ofstream shopOut(saveFolder + "/shop.txt");
                            shop_.saveShop(shopOut);
                        }
                        if (char_.size() > 1)
                        {
                            std::ofstream st2(saveFolder + "/skilltree2.txt");
                            char_[1]->getSkillTree()->SaveSkillTree(st2);
                        }

                        {
                            std::ofstream charOut(saveFolder + "/character.txt");
                            if (charOut.is_open()) {
                                Character::saveCharacters(char_, configPath_ + "/character.txt");
                            }
                        }
                        info_.setString("Saved to: " + saveFolder);
                    }
                }
                continue;
            }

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
                        editingPath_ = true;
                        pathInput_.clear();
                        pathInput_.setText("./");
                        pathInput_.setSelected(true);
                        break;

                    case Back:
                        running = false;
                        break;
                    }
                }
            }
        }

        window.clear();
        window.draw(bgSpr_);
        window.draw(title_);
        window.draw(info_);
        if (editingPath_)
        {
            pathInput_.drawTo(window);
        }
        else
        {
            for (int i = 0; i < 3; ++i)
            {
                buttons_[i].setFillColor(i == selected_ ? sf::Color::Yellow : sf::Color::White);
                window.draw(buttons_[i]);
            }
        }
        window.display();
    }
}