// src/gui/shop.cpp
#include <SFML/Graphics.hpp>
#include <iostream>

// Called from main menu when user selects SHOP
void runShop(sf::RenderWindow &window)
{
    window.setTitle("Shop");

    // 1) Load placeholder image
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/shop_placeholder.jpg"))
    {
        std::cerr << "Failed to load shop placeholder\n";
        return;
    }
    sf::Sprite bg(bgTex);

    // 2) Scale & center (cover fit)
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
    if (!font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf"))
        font = sf::Font(); // fallback default
    sf::Text back("< Back", font, 24);
    back.setFillColor(sf::Color::White);
    back.setPosition(10.f, 10.f);

    // 4) Event loop
    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return; // back to menu

            if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left)
            {
                auto world = window.mapPixelToCoords(
                    {e.mouseButton.x, e.mouseButton.y});
                if (back.getGlobalBounds().contains(world))
                    return; // user clicked back
            }
        }

        // 5) Draw
        window.clear();
        window.draw(bg);
        window.draw(back);
        window.display();
    }
}