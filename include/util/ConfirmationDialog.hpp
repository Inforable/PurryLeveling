#ifndef CONFIRMATIONDIALOG_HPP
#define CONFIRMATIONDIALOG_HPP

#include <SFML/Graphics.hpp>
#include "textbox/Textbox.hpp"
#include "button/Button.hpp"

class ConfirmationDialog {
public:
    ConfirmationDialog(sf::Font& font);

    // Show the dialog with given message and track which questID is pending
    void show(const std::string& message, const int& questID);

    void hide();

    // Is the dialog currently visible?
    bool isVisible() const;

    bool isAccepted() const { return accepted; }

    // Handle mouse/click events; returns true if "Yes" was clicked
    void handleInput(const sf::Event& e);

    // Draws the dialog onto the window
    void draw(sf::RenderWindow& window);

    int pendingQuestID;  // filled by show()

private:
    bool visible;
    bool accepted = false;
    sf::RectangleShape background;
    Textbox messageBox;
    Button yesButton;
    Button noButton;
};

#endif // CONFIRMATIONDIALOG_HPP