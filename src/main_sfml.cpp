// src/main_sfml.cpp
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

// forward declarations
void runRuins(sf::RenderWindow &win);
// void runForest(sf::RenderWindow &win);
// void runTundra(sf::RenderWindow &win);
void runShop(sf::RenderWindow &window);
void runTavern(sf::RenderWindow &window);

// display a vertical menu, return selected index or ‑1 if window closed
int showMenu(sf::RenderWindow &window,
             sf::Sprite &background,
             sf::Font &font,
             const std::vector<std::string> &items)
{
    const unsigned W = window.getSize().x;
    std::vector<sf::Text> texts;
    for (auto &s : items)
    {
        sf::Text t(s, font, 48);
        t.setFillColor(sf::Color::White);
        texts.push_back(t);
    }
    for (size_t i = 0; i < texts.size(); ++i)
    {
        float x = (W - texts[i].getGlobalBounds().width) * 0.5f;
        float y = 200.f + i * 100.f;
        texts[i].setPosition(x, y);
    }

    int sel = 0;
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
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
            texts[i].setFillColor(i == sel ? sf::Color::Yellow : sf::Color::White);

        window.clear();
        window.draw(background);
        for (auto &t : texts)
            window.draw(t);
        window.display();
    }
    return -1;
}

int main()
{
    const unsigned W = 1080, H = 720;
    sf::RenderWindow window({W, H}, "ZZZ");
    window.setFramerateLimit(60);

    // load background
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/main-menu-bg.png"))
        return -1;
    sf::Sprite bgSpr(bgTex);

    // cover‐fit to window size
    auto imgSz = bgTex.getSize();
    float scale = std::max(W / (float)imgSz.x, H / (float)imgSz.y);
    bgSpr.setScale(scale, scale);
    float px = (W - imgSz.x * scale) * 0.5f;
    float py = (H - imgSz.y * scale) * 0.5f;
    bgSpr.setPosition(px, py);

    // load font
    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf"))
    {
        std::cerr << "Failed to load font\n";
        return -1;
    }

    std::vector<std::string> menuItems = {
        "ENTER DUNGEON",
        "SHOP",
        "TAVERN",
        "EXIT"};

    while (window.isOpen())
    {
        window.setTitle("ZZZ");

        int choice = showMenu(window, bgSpr, font, menuItems);
        if (choice < 0 || choice == 3) // exit
            break;

        switch (choice)
        {
        case 0:
            runRuins(window);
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

        // reset view in case dungeon changed it
        window.setView(window.getDefaultView());
    }

    return 0;
}