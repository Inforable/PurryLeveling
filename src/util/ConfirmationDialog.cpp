#include "util/ConfirmationDialog.hpp"

ConfirmationDialog::ConfirmationDialog(sf::Font& font)
    : visible(false)
    , messageBox(18, sf::Color::White, false)
    , yesButton("Yes", font)
    , noButton("No", font)
{
    // semi-transparent dark background
    background.setSize({300.f, 150.f});
    background.setFillColor(sf::Color(0, 0, 0, 200));
    background.setOrigin(background.getSize() / 2.f);

    // Setup message box
    messageBox.setFont(font);
    messageBox.setPosition({0.f, 0.f});

    // Setup buttons size/position relative to center later
    yesButton.setSize({50.f, 30.f});
    noButton.setSize({50.f, 30.f});
}

void ConfirmationDialog::show(const std::string& message, const int& questID) {
    visible = true;
    accepted = false;
    pendingQuestID = questID;
    messageBox.setText(message);

    // Center all elements in next draw call
}

void ConfirmationDialog::hide() {
    visible   = false;
}

bool ConfirmationDialog::isVisible() const {
    return visible;
}

void ConfirmationDialog::handleInput(const sf::Event& e) {
    if (!visible) return;

    if (e.type == sf::Event::MouseButtonPressed) {
        if (yesButton.isMouseOver(e)) {
            visible = false;
            accepted = true;
            hide();
            // QuestManager will check pendingQuestID after dialog closes
        }
        else if (noButton.isMouseOver(e)) {
            visible = false;
            accepted = false;
            hide();
        }
    }
}

void ConfirmationDialog::draw(sf::RenderWindow& window) {
    if (!visible) return;

    // compute center of window
    sf::Vector2f winSize = static_cast<sf::Vector2f>(window.getSize());
    sf::Vector2f center = winSize / 2.f;

    // draw background
    background.setPosition(center);
    window.draw(background);

    // draw message
    sf::FloatRect bg = background.getGlobalBounds();
    messageBox.setPosition({center.x - bg.width/2 + 10.f,
                            center.y - bg.height/2 + 10.f});
    messageBox.drawTo(window);

    // draw buttons
    float btnY = center.y + bg.height/2 - 40.f;
    yesButton.setPosition({center.x - 60.f, btnY});
    noButton.setPosition({center.x + 10.f, btnY});
    yesButton.draw(window);
    noButton.draw(window);
}
