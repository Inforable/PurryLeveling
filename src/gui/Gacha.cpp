#include "gui/Gacha.hpp"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <SFML/System.hpp>
#include <limits>
#include <SFML/Audio.hpp>

GachaAnimation::GachaAnimation(sf::RenderWindow &window)
    : window_(window), rng_(std::random_device{}()), running_(false), idleSpeed_(50.f), fastSpeed_(400.f), currentSpeed_(idleSpeed_)
{
    font_.loadFromFile("assets/fonts/Silver.ttf");
    loadAssets();
    initUI();

    // ——— audio setup ———
    if (!drawBuffer_.loadFromFile("assets/audios/draw-sound.wav"))
        ; // handle error
    drawSound_.setBuffer(drawBuffer_);
    drawSound_.setLoop(true); // loop while spinning

    if (!winBuffer_.loadFromFile("assets/audios/win-alert.wav"))
        ; // handle error
    winSound_.setBuffer(winBuffer_);
}

sf::Color GachaAnimation::rarityColor(const std::string &r)
{
    if (r == "S")
        return sf::Color(255, 215, 0);
    else if (r == "A")
        return sf::Color(135, 206, 250);
    else if (r == "B")
        return sf::Color(144, 238, 144);
    else if (r == "C")
        return sf::Color(255, 182, 193);
    else if (r == "D")
        return sf::Color(221, 160, 221);
    else
        return sf::Color(192, 192, 192);
}

void GachaAnimation::loadAssets()
{
    ids_ = ItemDatabase::getItemOrderbyLine();
    textures_.reserve(ids_.size());
    sprites_.reserve(ids_.size());

    auto winSize = window_.getSize();
    float startX = float(winSize.x) + TARGET_SIZE;
    float gap = TARGET_SIZE + 20.f;

    for (size_t i = 0; i < ids_.size(); ++i)
    {
        const auto &id = ids_[i];
        sf::Texture tex;
        if (!tex.loadFromFile("assets/item/" + id + ".png"))
            continue;
        textures_.push_back(std::move(tex));
        sf::Sprite spr(textures_.back());

        auto b = spr.getLocalBounds();
        float s = std::min(TARGET_SIZE / b.width, TARGET_SIZE / b.height);
        spr.setScale(s, s);
        spr.setOrigin(b.width / 2.f, b.height / 2.f);

        float x = startX + i * gap;
        float y = float(winSize.y) / 2.f;
        spr.setPosition(x, y);

        sprites_.push_back(spr);
    }

    // Gradient background
    auto ws = window_.getSize();
    background_.setPrimitiveType(sf::Quads);
    background_.resize(4);
    sf::Color topColor(30, 30, 60);
    sf::Color bottomColor(10, 10, 20);
    background_[0] = {{0.f, 0.f}, topColor};
    background_[1] = {{float(ws.x), 0.f}, topColor};
    background_[2] = {{float(ws.x), float(ws.y)}, bottomColor};
    background_[3] = {{0.f, float(ws.y)}, bottomColor};
}

void GachaAnimation::initUI()
{
    auto winSize = window_.getSize();
    float centerX = winSize.x / 2.f;
    float centerY = winSize.y / 2.f;

    // Start button
    startButton_.setFont(font_);
    startButton_.setString("DRAW");
    startButton_.setCharacterSize(24);
    startButton_.setFillColor(sf::Color::White);
    auto tb = startButton_.getLocalBounds();
    startButton_.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    startButton_.setPosition(centerX, centerY + TARGET_SIZE + 60.f);

    // Info text placeholder
    infoText_.setFont(font_);
    infoText_.setCharacterSize(24);
    infoText_.setFillColor(sf::Color::White);
    infoText_.setString("");
}

void GachaAnimation::run()
{
    sf::Clock dtClock;
    sf::Clock spinClock;
    bool resultShown = false;
    sf::Sprite finalSprite;
    float finalScale = 1.f;
    sf::Text okButton;

    // Prepare OK button
    okButton.setFont(font_);
    okButton.setString("OK");
    okButton.setCharacterSize(24);
    okButton.setFillColor(sf::Color::White);
    auto ob = okButton.getLocalBounds();
    okButton.setOrigin(ob.left + ob.width / 2.f, ob.top + ob.height / 2.f);

    float spinDuration = 0.f;
    float flashTime = 0.f;
    const float FLASH_DUR = 0.2f;

    while (window_.isOpen())
    {
        sf::Event e;
        while (window_.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                return;

            // START DRAW
            if (!running_ && !resultShown && e.type == sf::Event::MouseButtonPressed)
            {
                auto m = sf::Mouse::getPosition(window_);
                if (startButton_.getGlobalBounds().contains(sf::Vector2f(m)))
                {
                    // randomize spin duration and speed
                    std::uniform_real_distribution<float> durDist(0.1f, 0.2f);
                    spinDuration = durDist(rng_);
                    std::uniform_real_distribution<float> speedDist(1400.f, 2400.f);
                    currentSpeed_ = speedDist(rng_);

                    running_ = true;
                    spinClock.restart();

                    // ▶️ play draw sound (looping)
                    drawSound_.play();
                }
            }
            // OK CLICK
            else if (resultShown && e.type == sf::Event::MouseButtonPressed)
            {
                auto m = sf::Mouse::getPosition(window_);
                if (okButton.getGlobalBounds().contains(sf::Vector2f(m)))
                {
                    resultShown = false;
                    infoText_.setString("");
                    currentSpeed_ = idleSpeed_;
                    flashTime = FLASH_DUR; // ensure flash won't replay
                }
            }
        }

        float dt = dtClock.restart().asSeconds();

        // Spin / decel logic
        if (running_)
        {
            float spinTime = spinClock.getElapsedTime().asSeconds();
            if (spinTime > spinDuration)
            {
                currentSpeed_ = std::max(idleSpeed_, currentSpeed_ - 200.f * dt);
                if (currentSpeed_ <= idleSpeed_)
                {
                    running_ = false;
                    resultShown = true;
                    flashTime = 0.f; // reset flash

                    // 🛑 stop draw sound, 🔊 play win alert
                    drawSound_.stop();
                    winSound_.play();

                    // pick final item
                    float cx = window_.getSize().x / 2.f;
                    float cy = window_.getSize().y / 2.f - 60;
                    int best = 0;
                    float mind = std::numeric_limits<float>::infinity();
                    for (size_t i = 0; i < sprites_.size(); ++i)
                    {
                        float d = std::abs(sprites_[i].getPosition().x - cx);
                        if (d < mind)
                        {
                            mind = d;
                            best = i;
                        }
                    }

                    finalSprite = sprites_[best];
                    finalScale = finalSprite.getScale().x * 2.f;
                    finalSprite.setScale(finalScale, finalScale);
                    finalSprite.setPosition(
                        cx,
                        cy - (TARGET_SIZE + GLOW_THICK * 2) - 20.f);

                    // build details string
                    Item *it = ItemDatabase::getItem(ids_[best]);
                    std::ostringstream ss;
                    ss
                        << "Name       : " << it->getName() << " (" << it->getRarity() << ")\n"
                        << "Final Phys : " << it->getFinalValuePyhsical() << "\n"
                        << "Final Mag  : " << it->getFinalValueMagical() << "\n\n"
                        << "Effects    : ";
                    auto effects = it->getEffects();
                    for (size_t j = 0; j < effects.size(); ++j)
                    {
                        ss << effects[j];
                        if (j + 1 < effects.size())
                            ss << ", ";
                    }

                    infoText_.setString(ss.str());
                    infoText_.setCharacterSize(36); // larger font
                    infoText_.setFillColor(sf::Color::White);

                    // center below strip
                    auto ib2 = infoText_.getLocalBounds();
                    float stripBot = (window_.getSize().y / 2.f) + (TARGET_SIZE + GLOW_THICK * 2);
                    infoText_.setOrigin(ib2.left + ib2.width / 2.f, ib2.top);
                    infoText_.setPosition(cx, stripBot + 20.f);

                    // position OK button beneath details
                    float okY = infoText_.getPosition().y + ib2.height + 30.f;
                    okButton.setPosition(cx, okY);
                }
            }
        }

        // move sprites
        const float gap = TARGET_SIZE + 20.f;
        for (auto &spr : sprites_)
        {
            spr.move(-currentSpeed_ * dt, 0.f);
            if (spr.getPosition().x < -TARGET_SIZE)
            {
                float maxX = -std::numeric_limits<float>::infinity();
                for (auto &o : sprites_)
                    maxX = std::max(maxX, o.getPosition().x);
                spr.setPosition(maxX + gap, spr.getPosition().y);
            }
        }

        // draw everything
        window_.clear();
        window_.draw(background_);
        for (size_t i = 0; i < sprites_.size(); ++i)
        {
            sf::CircleShape ring(TARGET_SIZE / 2 + GLOW_THICK);
            ring.setOrigin(TARGET_SIZE / 2 + GLOW_THICK, TARGET_SIZE / 2 + GLOW_THICK);
            ring.setPosition(sprites_[i].getPosition());
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineThickness(GLOW_THICK);
            ring.setOutlineColor(
                rarityColor(ItemDatabase::getItem(ids_[i])->getRarity()));
            window_.draw(ring);
            window_.draw(sprites_[i]);
        }

        // center marker line
        float cx = window_.getSize().x / 2.f;
        float cy = window_.getSize().y / 2.f;
        float lineH = TARGET_SIZE + GLOW_THICK * 2 + 10.f;
        sf::RectangleShape midLine({4.f, lineH});
        midLine.setFillColor(sf::Color(255, 100, 100));
        midLine.setPosition(cx - 2.f, cy - lineH / 2.f);
        window_.draw(midLine);

        if (resultShown)
        {
            // flash overlay for first FLASH_DUR seconds
            if (flashTime < FLASH_DUR)
            {
                flashTime += dt;
                sf::RectangleShape flashRect(sf::Vector2f(window_.getSize()));
                float alpha = 255 * (1 - flashTime / FLASH_DUR);
                flashRect.setFillColor(sf::Color(255, 255, 255, sf::Uint8(alpha)));
                window_.draw(flashRect);
            }
            window_.draw(finalSprite);
            window_.draw(infoText_);
            window_.draw(okButton);
        }
        else
        {
            window_.draw(startButton_);
        }

        window_.display();
    }
}
