#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "util/DialogueManager.hpp"
#include <vector>
#include "character/Fighter.hpp"
#include "character/Assassin.hpp"
#include "character/Berserker.hpp"
#include "character/Mage.hpp"
#include "character/Necromancer.hpp"
#include "mob/Mob.hpp"

int main()
{
    // 0) Try Textbox
    Font silver;
    silver.loadFromFile("assets/fonts/Silver.ttf");

    // 1) Load background and set window size
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/tiles/main-menu-bg.png");
    sf::Sprite bg(bgTex);
    unsigned int w = bgTex.getSize().x;
    unsigned int h = bgTex.getSize().y;

    sf::RenderWindow window({1080, 720}, "SFML Sprite Animation");
    window.setFramerateLimit(60);

    // 1.5) Try Dialogue
    window.setView(window.getDefaultView());
    DialogueManager dm;
    dm.layout(window);
    
    dm.loadDialogueFromFile("data/dialogue/act1/chapter1.json");
    dm.setPlayerName("Ash");
    dm.setPartnerName("Matoi");
    dm.startDialogue("mission1_intro");

    // Main loop
    while (window.isOpen())
    {
        sf::Event ev;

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

        
        window.clear();
        window.draw(bgSprite); // draw background

        // Draw textbox
        //tb.drawTo(window);

        // Draw dialogue
        dm.draw(window);


        window.display();
    }

    return 0;
}