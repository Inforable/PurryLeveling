#include "button/Button.hpp"

Button::Button(const std::string& label, const sf::Font& font, unsigned int charSize)
    : text_(label, font, charSize)
{
    // background style
    shape_.setFillColor(sf::Color(70, 70, 70, 200));
    shape_.setOutlineColor(sf::Color::White);
    shape_.setOutlineThickness(2.f);

    // size to fit label + padding
    sf::FloatRect tb = text_.getLocalBounds();
    shape_.setSize({tb.width + 20.f, tb.height + 20.f});
    text_.setPosition(shape_.getPosition().x + 10.f,
                      shape_.getPosition().y + 10.f);
}

void Button::setPosition(const sf::Vector2f& pos) {
    shape_.setPosition(pos);
    sf::FloatRect tb = text_.getLocalBounds();
    text_.setPosition(
        pos.x + (shape_.getSize().x - tb.width) / 2.f,
        pos.y + (shape_.getSize().y - tb.height) / 2.f - 5.f
    );
}

void Button::setSize(const sf::Vector2f& size) {
    shape_.setSize(size);
    sf::FloatRect tb = text_.getLocalBounds();
    text_.setPosition(
        shape_.getPosition().x + (size.x - tb.width) / 2.f,
        shape_.getPosition().y + (size.y - tb.height) / 2.f - 5.f
    );
}

bool Button::isMouseOver(const sf::Event& e) const {
    if (e.type != sf::Event::MouseButtonPressed) return false;
    sf::Vector2f p((float)e.mouseButton.x, (float)e.mouseButton.y);
    return shape_.getGlobalBounds().contains(p);
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(shape_);
    window.draw(text_);
}