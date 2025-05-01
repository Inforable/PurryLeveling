#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "item/ItemDatabase.hpp"
#include <vector>
#include <random>
#include <string>

class GachaAnimation
{
public:
    // Construct with your game window
    GachaAnimation(sf::RenderWindow &window, sf::Font& font_);

    // Run the pull animation and reveal
    void run();

private:
    sf::RenderWindow &window_;
    sf::Font& font_;
    sf::VertexArray background_; // radial gradient backdrop
    sf::Text startButton_;
    sf::Text infoText_;

    std::vector<std::string> ids_;
    std::vector<sf::Texture> textures_;
    std::vector<sf::Sprite> sprites_;

    std::mt19937 rng_;
    bool running_;
    float idleSpeed_; // px per second when idle
    float fastSpeed_; // px per second during spin
    float currentSpeed_;

    static constexpr float TARGET_SIZE = 72.f;
    static constexpr float GLOW_THICK = 4.f;

    void loadAssets();
    void initUI();
    void buildBackground();
    sf::Color rarityColor(const std::string &rarity);

    // SOUND
    sf::SoundBuffer drawBuffer_;
    sf::SoundBuffer winBuffer_;
    sf::Sound drawSound_;
    sf::Sound winSound_;
};
