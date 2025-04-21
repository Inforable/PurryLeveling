#include <SFML/Graphics.hpp>
#include <vector>
#include "character/Fighter.hpp"
#include "character/Assassin.hpp"
#include "character/Berserker.hpp"
#include "character/Mage.hpp"
#include "character/Necromancer.hpp"

int main()
{
    // 1) background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/tiles/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    unsigned w = bgTex.getSize().x, h = bgTex.getSize().y;
    sf::RenderWindow win({w, h}, "SFML Sprite Animation");
    win.setFramerateLimit(60);

    // 2) instantiate (ctor loads idle frames)
    Fighter fighter("Fighter");
    Assassin assassin("Assassin");
    Mage mage("Mage");
    Berserker berserker("Berserker");
    Necromancer necro("Necromancer");

    std::vector<Character *> heroes = {
        &fighter, &assassin, &mage, &berserker, &necro};

    // 3) layout centered row
    const float dispSize = 125.f, gapX = 40.f;
    float totalW = heroes.size() * dispSize + (heroes.size() - 1) * gapX;
    float startX = (w - totalW) * 0.5f;
    float posY = (h - dispSize) * 0.5f;
    for (size_t i = 0; i < heroes.size(); i++)
        heroes[i]->setIdlePosition(
            startX + i * (dispSize + gapX),
            posY);

    // 4) main loop
    sf::Clock clock;
    while (win.isOpen())
    {
        sf::Event e;
        while (win.pollEvent(e))
            if (e.type == sf::Event::Closed)
                win.close();

        float dt = clock.restart().asSeconds();
        for (auto c : heroes)
            c->updateIdle(dt);

        win.clear();
        win.draw(bg);
        for (auto c : heroes)
            c->drawIdle(win);
        win.display();
    }

    return 0;
}