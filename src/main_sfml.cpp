#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include <vector>
#include <string>
#include <algorithm>

int main()
{
    // 0) Try Textbox
    Font silver;
    silver.loadFromFile("assets/fonts/Silver.ttf");
    Textbox tb(30, Color::White, false);
    tb.setFont(silver);
    tb.setPosition({100.f, 100.f});

    // 1) Load background and set window size
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/tiles/main-menu-bg.png");
    sf::Sprite bgSprite(bgTex);
    unsigned int bgW = bgTex.getSize().x;
    unsigned int bgH = bgTex.getSize().y;

    sf::RenderWindow window({bgW, bgH}, "SFML Sprite Animation");
    window.setFramerateLimit(60);

    // 1.5) Try Dialogue
    window.setView(window.getDefaultView());
    DialogueManager dm;
    dm.layout(window);
    
    dm.loadDialogueFromFile("data/dialogue/act1/chapter1.json");
    dm.setPlayerName("Ash");
    dm.startDialogue("mission1_intro");

    // 2) Soldier setup (24×24 sub-region from 600×100 sheet)
    sf::Texture soldierTex;
    soldierTex.loadFromFile("assets/images/unit/character/fighter/Soldier-Idle.png");
    soldierTex.setSmooth(false);
    const int sFrames = 6, frameW = 100, frameH = 100;
    const int subW = 24, subH = 24;
    const float dispSize = 125.f;
    const float sScale = dispSize / subW;
    sf::Sprite soldier(soldierTex);
    soldier.setScale(sScale, sScale);

    // 3) Assassin setup
    sf::Texture aTex;
    aTex.loadFromFile("assets/images/unit/character/assassin/Assassin-Idle.png");
    aTex.setSmooth(false);
    const int aFrames = 10, aW = 32, aH = 32;
    const float aScale = dispSize / aH;
    sf::Sprite assassin(aTex);
    assassin.setScale(aScale, aScale);

    // 4) Mage setup
    sf::Texture mTex;
    mTex.loadFromFile("assets/images/unit/character/mage/Mage-Idle-2.png");
    mTex.setSmooth(false);
    const int mFrames = 4, mW = 21, mH = 21;
    const float mScale = dispSize / mH;
    sf::Sprite mage(mTex);
    mage.setScale(mScale, mScale);

    // 5) Mobs setup
    std::vector<std::string> mobNames = {"skeleton1", "skeleton2", "skull", "vampire"};
    const int mbFrames = 4, mbW = 16, mbH = 16;
    const float mbScale = dispSize / mbH;
    std::vector<std::vector<sf::Texture>> mbTex(mobNames.size());
    std::vector<sf::Sprite> mbSpr(mobNames.size());
    for (size_t i = 0; i < mobNames.size(); i++)
    {
        for (int f = 1; f <= mbFrames; f++)
        {
            sf::Texture t;
            t.loadFromFile("assets/images/unit/mob/" + mobNames[i] + "/v2/" + mobNames[i] + "_v2_" + std::to_string(f) + ".png");
            t.setSmooth(false);
            mbTex[i].push_back(std::move(t));
        }
        mbSpr[i].setTexture(mbTex[i][0]);
        mbSpr[i].setScale(mbScale, mbScale);
    }

    // 6) Compute group dimensions & centered start positions
    const float gapX = 40.f, gapY = 40.f;
    float topW = dispSize + gapX + aW * aScale + gapX + mW * mScale;
    float botW = mobNames.size() * mbW * mbScale + (mobNames.size() - 1) * gapX;
    float groupW = std::max(topW, botW);
    float groupH = dispSize + gapY + mbH * mbScale;
    float startX = (bgW - groupW) * 0.5f;
    float startY = (bgH - groupH) * 0.5f;

    sf::Clock clock;
    const float fpsS = 6.f, fpsA = 8.f, fpsM = 6.f, fpsMb = 6.f;

    // Main loop
    while (window.isOpen())
    {
        sf::Event ev;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) tb.setSelected(false);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) tb.setSelected(true);

        while (window.pollEvent(ev)){
            switch (ev.type){
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::Resized:
                    dm.layout(window);
                    break;
                default:
                    dm.handleInput(ev);
                    break;
            }
        }
        float t = clock.getElapsedTime().asSeconds();
        window.clear();
        window.draw(bgSprite); // draw background

        // Draw textbox
        //tb.drawTo(window);

        // Draw dialogue
        dm.draw(window);

        // // Soldier
        // int si = int(t * fpsS) % sFrames;
        // int sx0 = si * frameW + (frameW - subW) / 2;
        // int sy0 = (frameH - subH) / 2;
        // soldier.setTextureRect({sx0, sy0, subW, subH});
        // soldier.setPosition(startX, startY);
        // window.draw(soldier);

        // // Assassin
        // int ai = int(t * fpsA) % aFrames;
        // assassin.setTextureRect({ai * aW, 0, aW, aH});
        // assassin.setPosition(startX + dispSize + gapX, startY);
        // window.draw(assassin);

        // // Mage
        // int mi = int(t * fpsM) % mFrames;
        // mage.setTextureRect({mi * mW, 0, mW, mH});
        // mage.setPosition(startX + dispSize + gapX + aW * aScale + gapX, startY);
        // window.draw(mage);

        // // Mobs (second row)
        // float mx = startX;
        // float my = startY + dispSize + gapY;
        // for (size_t i = 0; i < mbSpr.size(); i++)
        // {
        //     int mbi = int(t * fpsMb) % mbFrames;
        //     mbSpr[i].setTexture(mbTex[i][mbi]);
        //     mbSpr[i].setPosition(mx, my);
        //     window.draw(mbSpr[i]);
        //     mx += mbW * mbScale + gapX;
        // }

        window.display();
    }

    return 0;
}