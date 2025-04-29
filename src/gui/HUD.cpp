#include "gui/HUD.hpp"

HUD::HUD(Mode m)
    : mode_(m)
{
    font_.loadFromFile("assets/fonts/Silver.ttf");
    nameTxt_.setFont(font_);
    nameTxt_.setCharacterSize(32);
    lvlTxt_.setFont(font_);
    lvlTxt_.setCharacterSize(32);
    hpTxt_.setFont(font_);
    hpTxt_.setCharacterSize(24);
    manaTxt_.setFont(font_);
    manaTxt_.setCharacterSize(24);

    // Position them in a corner:
    nameTxt_.setPosition(10, 10);
    lvlTxt_.setPosition(10, 30);
    hpTxt_.setPosition(10, 50);
    manaTxt_.setPosition(10, 70);
}

void HUD::update()
{
    if (!unit_)
        return;
    nameTxt_.setString("Name: " + unit_->getName());
    lvlTxt_.setString("Level: " + std::to_string(unit_->getLevel()));
    if (mode_ == Mode::Battle)
    {
        hpTxt_.setString(
            "HP: " + std::to_string(unit_->getCurrentHP()) + "/" + std::to_string(unit_->getMaxHP()));
        manaTxt_.setString(
            "MP: " + std::to_string(unit_->getCurrentMana()) + "/" + std::to_string(unit_->getMaxMana()));
    }
}

void HUD::draw(sf::RenderWindow &rw)
{
    // save the current view
    sf::View old = rw.getView();
    // switch to the default (pixel) view
    rw.setView(rw.getDefaultView());

    // draw HUD texts in screen space
    rw.draw(nameTxt_);
    rw.draw(lvlTxt_);
    if (mode_ == Mode::Battle)
    {
        rw.draw(hpTxt_);
        rw.draw(manaTxt_);
    }

    // restore the previous view
    rw.setView(old);
}