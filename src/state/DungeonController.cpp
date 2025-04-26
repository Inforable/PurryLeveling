#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

// ctor: initialize dungeon_ via initializer list
DungeonController::DungeonController(sf::RenderWindow &win,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(win), dungeon_(startRank), hud_(HUD::Mode::Dungeon), mapFile_(tmxFile)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Retrieve dynamic floor
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();

    // Starting chamber at (0,0)
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    // Create player avatar
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_[0].get();
    hero_->initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    // Position sprite at screen center
    auto winSize = window_.getSize();
    basePos_ = sf::Vector2f(winSize.x * 0.5f, winSize.y * 0.5f);
    hero_->setIdlePosition(basePos_.x, basePos_.y);

    // Movement step per chamber
    step_ = 50.f;

    // Setup camera & shader
    camera_ = window_.getDefaultView();
    camera_.zoom(0.2f);
    sceneRT_.create(winSize.x, winSize.y);
    if (!torchShader_.loadFromFile("src/gui/shaders/torch.frag", sf::Shader::Fragment))
    {
        throw std::runtime_error("Failed to load torch shader");
    }
    torchShader_.setUniform("radius", 150.f);
    torchShader_.setUniform("falloff", 200.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        hero_->updateIdle(dt);
        updateView();
        renderScene();
    }
}

void DungeonController::handleInput()
{
    sf::Event ev;
    while (window_.pollEvent(ev))
    {
        if (ev.type == sf::Event::Closed)
            window_.close();

        if (ev.type == sf::Event::KeyPressed)
        {
            int oldX = curChamber_.x;
            int oldY = curChamber_.y;
            int cx = oldX;
            int cy = oldY;

            // Move if there is a door in that direction
            Chamber *current = currentFloor_->getChamber(oldX, oldY);
            if (current)
            {
                if (ev.key.code == sf::Keyboard::Left && current->getLeft())
                    cx = oldX - 1;
                else if (ev.key.code == sf::Keyboard::Right && current->getRight())
                    cx = oldX + 1;
                else if (ev.key.code == sf::Keyboard::Up && current->getUp())
                    cy = oldY - 1;
                else if (ev.key.code == sf::Keyboard::Down && current->getDown())
                    cy = oldY + 1;
            }

            if (cx != oldX || cy != oldY)
            {
                curChamber_ = {cx, cy};
                currentFloor_->visitChamber(cx, cy);
                Chamber *c = currentFloor_->getChamber(cx, cy);

                // Log
                std::cout << "Rank=" << dungeon_.getRank()
                          << "  Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to chamber (" << cx << "," << cy << ")"
                          << "  Type=" << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();

                // Update sprite position
                hero_->setIdlePosition(
                    basePos_.x + cx * step_,
                    basePos_.y + cy * step_);
            }
        }
    }
}

void DungeonController::updateView()
{
    camera_.setCenter(hero_->getIdlePosition());
}

void DungeonController::renderScene()
{
    window_.clear();
    // Draw hero
    hero_->drawIdle(window_);
    // Draw HUD
    hud_.update();
    hud_.draw(window_);
    window_.display();
}

void DungeonController::renderMinimap()
{
    // Omitted
}
