// src/gui/LoadandSave_GUI.cpp
#include "gui/LoadandSave_GUI.hpp"
#include "textbox/Textbox.hpp"
#include <SFML/Window/Clipboard.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>

LoadandSaveGUI::LoadandSaveGUI(std::string &sharedConfigPath,
                               ItemDatabase &db,
                               Shop &shop,
                               Inventory &inv)
    : configPath_(sharedConfigPath), db_(db), shop_(shop), inv_(inv)
{
    font_.loadFromFile("assets/fonts/Silver.ttf");

    title_.setFont(font_);
    title_.setString("LOAD / SAVE");
    title_.setCharacterSize(32);
    title_.setPosition(100, 50);

    info_.setFont(font_);
    info_.setCharacterSize(18);
    info_.setPosition(100, 100);
    updateInfo();

    // setup path textbox *lowered* to avoid overlap
    pathInput_.setFont(font_);
    pathInput_.setPosition({100, 140});
    pathInput_.setText(configPath_);

    // buttons…
    std::vector<std::string> names = {"LOAD", "SAVE", "BACK"};
    for (int i = 0; i < 3; ++i)
    {
        sf::Text t(names[i], font_, 24);
        t.setPosition(100, 180 + i * 40);
        buttons_.push_back(t);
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
    inv_.saveBackpack(out1);
    std::ofstream out2(configPath_ + "/equipment.txt");
    inv_.saveEquipment(out2);
    std::ofstream out3(configPath_ + "/item.txt");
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
                            inv_.loadBackpack(in1, db_);
                        }
                        {
                            std::ifstream in2(configPath_ + "/equipment.txt");
                            inv_.loadEquipment(in2, db_);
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
                            inv_.saveBackpack(out1);
                        }
                        {
                            std::ofstream out2(saveFolder + "/equipment.txt");
                            inv_.saveEquipment(out2);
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