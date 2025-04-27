#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    // label: button text, font: SFML font, charSize: text size
    Button(const std::string& label, const sf::Font& font, unsigned int charSize = 18);

    // set position of top-left corner
    void setPosition(const sf::Vector2f& pos);
    // override size (optional)
    void setSize(const sf::Vector2f& size);

    // returns true if a mouse-press event occurred within the button bounds
    bool isMouseOver(const sf::Event& e) const;

    // render the button (background + text)
    void draw(sf::RenderWindow& window) const;

private:
    sf::RectangleShape shape_;
    sf::Text text_;
};

#endif // BUTTON_HPP