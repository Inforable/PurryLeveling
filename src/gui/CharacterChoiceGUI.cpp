#include "gui/CharacterChoiceGUI.hpp"

// Include character subclass headers
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"

#include <iostream>

CharacterChoiceGUI::CharacterChoiceGUI(sf::RenderWindow &window, const std::string &backgroundImage)
    : window_(window), backgroundImage_(backgroundImage), selectedIndex_(0)
{
    if (!backgroundTex_.loadFromFile(backgroundImage_))
    {
        std::cerr << "Failed to load background image: " << backgroundImage_ << "\n";
    }
    backgroundSprite_.setTexture(backgroundTex_);
    sf::Vector2u texSize = backgroundTex_.getSize();
    backgroundSprite_.setScale(1080.f / texSize.x, 720.f / texSize.y);
    backgroundSprite_.setPosition(0.f, 0.f);

    font_.loadFromFile("assets/fonts/Silver.ttf");

    createCandidates();
    updateLayout();
}

void CharacterChoiceGUI::createCandidates()
{
    candidates_.clear();
    labels_.clear();

    auto addCandidate = [&](std::unique_ptr<Character> c)
    {
        std::string name = c->getName();
        sf::Text label;
        label.setFont(font_);
        label.setString(name);
        label.setCharacterSize(24);
        label.setStyle(sf::Text::Bold);
        labels_.push_back(label);
        candidates_.push_back(std::move(c));
    };

    {
        auto fighter = std::make_unique<Fighter>("Syafiq");
        fighter->initIdleFromSheet("assets/images/unit/character/fighter/Soldier-Idle.png", 100, 100, 6, 24, 24, 6.f, 24.f);
        for (int i = 0; i < 20; ++i) {
            fighter->levelUp();
            std::cout << "Level up" << std::endl;
        }
        std::cout << fighter->getLevel() << std::endl;
        addCandidate(std::move(fighter));
    }
    {
        auto assassin = std::make_unique<Assassin>("Riko");
        assassin->initIdleFromSheet("assets/images/unit/character/assassin/2assin_idle.png", 64, 64, 3, 64, 64, 8.f, 32.f);
        addCandidate(std::move(assassin));
    }
    {
        auto mage = std::make_unique<Mage>("Nau");
        mage->initIdleFromSheet("assets/images/unit/character/mage/Mage-Idle.png", 21, 21, 4, 21, 21, 6.f, 24.f);
        addCandidate(std::move(mage));
    }
    {
        auto berserker = std::make_unique<Berserker>("Fayadh");
        berserker->initIdleFromSheet("assets/images/unit/character/berserker/berserker_idle.png", 102, 102, 5, 102, 102, 6.f, 32.f);
        addCandidate(std::move(berserker));
    }
    {
        auto necro = std::make_unique<Necromancer>("Weka");
        necro->initIdleFromSheet("assets/images/unit/character/necromancer/owomancer_idle.png", 64, 64, 5, 64, 64, 6.f, 32.f);
        addCandidate(std::move(necro));
    }
}

void CharacterChoiceGUI::updateLayout()
{
    float spacing = 150.f;
    sf::Vector2u winSize = window_.getSize();
    float totalWidth = (candidates_.size() - 1) * spacing;
    float startX = (winSize.x - totalWidth) / 2.f;
    float yPos = winSize.y * 0.35f;

    for (size_t i = 0; i < candidates_.size(); ++i)
    {
        auto o_scale = candidates_[i]->getIdleScale();
        auto &sprite = candidates_[i]->getIdleSprite();
        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        float scale = (static_cast<int>(i) == selectedIndex_) ? 3.5f : 2.0f;

        sprite.setScale(scale * o_scale.x, scale * o_scale.y);

        float x = startX + i * spacing;
        float y = yPos;
        candidates_[i]->setIdlePosition(x, y);

        // Label below character
        labels_[i].setString(candidates_[i]->getName());
        labels_[i].setFillColor((int)i == selectedIndex_ ? sf::Color::Red : sf::Color::White);
        labels_[i].setCharacterSize(24);
        labels_[i].setStyle(sf::Text::Bold);
        auto b = labels_[i].getLocalBounds();
        labels_[i].setOrigin(b.width / 2.f, b.height / 2.f);
        labels_[i].setPosition(x, y + 60.f); // below the character sprite
    }
}

std::unique_ptr<Character> CharacterChoiceGUI::run()
{
    sf::Clock clock;
    while (window_.isOpen())
    {
        sf::Event event;
        while (window_.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window_.close();
                return nullptr;
            }
            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Left)
                {
                    selectedIndex_ = (selectedIndex_ == 0)
                                         ? static_cast<int>(candidates_.size()) - 1
                                         : selectedIndex_ - 1;
                    updateLayout();
                }
                else if (event.key.code == sf::Keyboard::Right)
                {
                    selectedIndex_ = (selectedIndex_ + 1) % static_cast<int>(candidates_.size());
                    updateLayout();
                }
                else if (event.key.code == sf::Keyboard::Enter)
                {
                    return std::move(candidates_[selectedIndex_]);
                }
            }
        }

        float dt = clock.restart().asSeconds();
        for (auto &c : candidates_)
            c->updateIdle(dt);

        window_.clear();
        window_.draw(backgroundSprite_);
        for (size_t i = 0; i < candidates_.size(); ++i)
        {
            candidates_[i]->drawIdle(window_);
            window_.draw(labels_[i]);
        }
        window_.display();
    }
    return nullptr;
}
