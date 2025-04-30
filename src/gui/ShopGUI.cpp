#include "../../include/gui/ShopGUI.hpp"

ShopGUI::ShopGUI(Shop* shop) : shop(shop), selectedIndex(0) {
    font.loadFromFile("assets/fonts/Silver.ttf");

    if (!bgTexture.loadFromFile("assets/shop/shop_bg.png")) {
        cerr << "Gagal untuk memuat background shop" << endl;
    }
    bgSprite.setTexture(bgTexture);

    auto bgSize = bgTexture.getSize();
    bgSprite.setScale(1080.f / bgSize.x, 720.f / bgSize.y);

    titleText.setFont(font);
    titleText.setString("Item Shop");
    titleText.setCharacterSize(32);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(50, 20);

    updateDisplay();
}

void ShopGUI::updateDisplay() {
    itemCards.clear();
    auto items = shop->getAllItems();

    float startX = 80.f;
    float startY = 100.f;
    float cardWidth = 200.f;
    float cardHeight = 120.f;
    int columns = 4;
    float spacing = 30.f;

    for (size_t i = 0; i < items.size(); ++i) {
        Item* item = items[i];
        ItemCardShop card(item, shop->getPrice(item->getId()), shop->getStock(item->getId()), &font);
        card.setPosition(startX + (i % columns) * (cardWidth + spacing),
                         startY + (i / columns) * (cardHeight + spacing));
        card.setSelected(i == selectedIndex);
        itemCards.push_back(card);
    }
}

void ShopGUI::handleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        int maxIndex = shop->getAllItems().size() - 1;
        if (event.key.code == sf::Keyboard::Down)
            selectedIndex = std::min(selectedIndex + 1, maxIndex);
        if (event.key.code == sf::Keyboard::Up)
            selectedIndex = std::max(selectedIndex - 1, 0);
        updateDisplay();
    }
}

void ShopGUI::render(sf::RenderWindow& window) {
    window.draw(bgSprite);

    window.draw(titleText);
    for (auto& card : itemCards)
        card.draw(window);
}

void ShopGUI::run(sf::RenderWindow& window) {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                return;
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                return;

            handleInput(event);
        }

        window.clear(sf::Color::Black);
        render(window);
        window.display();
    }
}

void runShop(sf::RenderWindow& window) {
    ItemDatabase::loadItem("config/item.txt");
    Shop shop;
    shop.loadShop("config/shop.txt");

    ShopGUI gui(&shop);
    gui.run(window);
}