// src/gui/tavern.cpp
#include <SFML/Graphics.hpp>
#include <iostream>

// Called from main_sfml.cpp when user picks "TAVERN"
void runTavern(sf::RenderWindow &window)
{
    window.setTitle("Tavern");

    // 1) Load placeholder image
    sf::Texture bgTex;
    if (!bgTex.loadFromFile("assets/images/background/tavern_placeholder.png"))
    {
        std::cerr << "Failed to load tavern placeholder\n";
        return;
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
    if (!font.loadFromFile("/usr/share/fonts/truetype/msttcorefonts/arial.ttf"))
    {
        std::cerr << "Failed to load font, using default\n";
    }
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
                return; // go back to menu

            if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f pos = window.mapPixelToCoords(
                    {e.mouseButton.x, e.mouseButton.y});
                if (back.getGlobalBounds().contains(pos))
                    return; // back to menu
            }
        }

        // 5) Draw
        window.clear();
        window.draw(bg);
        window.draw(back);
        window.display();
    }
}