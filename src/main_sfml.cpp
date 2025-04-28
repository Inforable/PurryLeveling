#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"
#include "unit/mob/Mob.hpp"
#include "unit/mob/SkeletonMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/LastingEffect.hpp"
int main()
{
    // 1) background
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/tiles/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    unsigned int w = bgTex.getSize().x;
    unsigned int h = bgTex.getSize().y;

    sf::RenderWindow win({w, h}, "SFML Sprite Animation");
    win.setFramerateLimit(60);

    // 2) instantiate heroes
    Fighter fighter("Fighter");
    Assassin assassin("Assassin");
    Mage mage("Mage");
    Berserker berserker("Berserker");
    Necromancer necro("Necromancer");

    // load their idle animations
    fighter.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
    assassin.initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
    mage.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 125.f);
    berserker.initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
    necro.initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 21, 21, 6.f, 125.f);

    std::vector<Unit *> heroes = {
        &fighter, &assassin, &mage, &berserker, &necro};

    // 3) instantiate mobs
    // std::vector<Mob> mobs = {
    //     Mob("skeleton1", 1, 10),
    //     Mob("skeleton2", 1, 12),
    //     Mob("skull", 1, 15),
    //     Mob("vampire", 1, 20)};
    // for (auto &m : mobs)
    //     m.initIdleFromFiles(
    //         "assets/images/unit/mob/" + m.getName() + "/v2",
    //         m.getName() + "_v2_", 4, 6.f, 125.f);

    // 4) layout heroes row
    const float dispSize = 125.f, gapX = 40.f;
    float totalW = heroes.size() * dispSize + (heroes.size() - 1) * gapX;
    float startX = (w - totalW) * 0.5f;
    float posY = (h - dispSize - dispSize - gapX) * 0.5f; // leave room for mobs
    for (size_t i = 0; i < heroes.size(); i++)
        heroes[i]->setIdlePosition(startX + i * (dispSize + gapX), posY);

    // 5) layout mobs row below
    // float mobY = posY + dispSize + gapX;
    // float mobTotalW = mobs.size() * dispSize + (mobs.size() - 1) * gapX;
    // float mobStartX = (w - mobTotalW) * 0.5f;
    // std::vector<Unit *> mobPtrs;
    // for (auto &m : mobs)
    //     mobPtrs.push_back(&m);
    // for (size_t i = 0; i < mobPtrs.size(); i++)
    //     mobPtrs[i]->setIdlePosition(mobStartX + i * (dispSize + gapX), mobY);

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
        // for (auto m : mobPtrs)
        //     m->updateIdle(dt);

        win.clear();
        win.draw(bg);
        for (auto c : heroes)
            c->drawIdle(win);
        // for (auto m : mobPtrs)
        //     m->drawIdle(win);
        win.display();
    }

    return 0;
}