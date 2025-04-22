#include <SFML/Graphics.hpp>
#include <vector>
#include "character/Fighter.hpp"
#include "character/Assassin.hpp"
#include "character/Berserker.hpp"
#include "character/Mage.hpp"
#include "character/Necromancer.hpp"
#include "mob/Mob.hpp"

int main()
{
    // Window constants
    const unsigned WINDOW_W = 1080;
    const unsigned WINDOW_H = 720;

    // 1) background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/background/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    bg.setScale(
        float(WINDOW_W) / bgTex.getSize().x,
        float(WINDOW_H) / bgTex.getSize().y);

    sf::RenderWindow win({WINDOW_W, WINDOW_H}, "SFML Sprite Animation");
    win.setFramerateLimit(60);

    // 2) instantiate heroes
    Fighter fighter("Fighter");
    Assassin assassin("Assassin");
    Mage mage("Mage");
    Berserker berserker("Berserker");
    Necromancer necro("Necromancer");

    // load their idle animations (display size is now 75 instead of 125)
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 75.f);
    assassin.initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 75.f);
    mage.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 75.f);
    berserker.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 75.f);
    necro.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 75.f);

    std::vector<Unit *> heroes = {
        &fighter, &assassin, &mage, &berserker, &necro};

    // 3) instantiate mobs
    std::vector<Mob> mobs = {
        Mob("skeleton1", 1, 10),
        Mob("skeleton2", 1, 12),
        Mob("skull", 1, 15),
        Mob("vampire", 1, 20)};
    for (auto &m : mobs)
        m.initIdleFromFiles(
            "assets/images/unit/mob/" + m.getName() + "/v2",
            m.getName() + "_v2_", 4, 6.f, 75.f);

    // 4) layout heroes row (using dispSize = 75)
    const float dispSize = 75.f, gapX = 40.f;
    float totalW = heroes.size() * dispSize + (heroes.size() - 1) * gapX;
    float startX = (WINDOW_W - totalW) * 0.5f;
    // leaving room for mobs, adjust vertical centering accordingly
    float posY = (WINDOW_H - dispSize - dispSize - gapX) * 0.5f;
    for (size_t i = 0; i < heroes.size(); i++)
        heroes[i]->setIdlePosition(startX + i * (dispSize + gapX), posY);

    // 5) layout mobs row below
    float mobY = posY + dispSize + gapX;
    float mobTotalW = mobs.size() * dispSize + (mobs.size() - 1) * gapX;
    float mobStartX = (WINDOW_W - mobTotalW) * 0.5f;
    std::vector<Unit *> mobPtrs;
    for (auto &m : mobs)
        mobPtrs.push_back(&m);
    for (size_t i = 0; i < mobPtrs.size(); i++)
        mobPtrs[i]->setIdlePosition(mobStartX + i * (dispSize + gapX), mobY);

    // 6) main loop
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
        for (auto m : mobPtrs)
            m->updateIdle(dt);

        win.clear();
        win.draw(bg);
        for (auto c : heroes)
            c->drawIdle(win);
        for (auto m : mobPtrs)
            m->drawIdle(win);
        win.display();
    }

    return 0;
}