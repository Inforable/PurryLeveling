#include "../../include/gui/ShopGUI.hpp"

ShopGUI::ShopGUI(Shop* shop) : shop(shop), selectedIndex(0), currentPage(0) {
    font.loadFromFile("assets/fonts/Silver.ttf");

    if (!bgTexture.loadFromFile("assets/shop/shop_bg.png")) {
        std::cerr << "Gagal memuat background shop\n";
    }
    bgSprite.setTexture(bgTexture);
    auto bgSize = bgTexture.getSize();
    bgSprite.setScale(1080.f / bgSize.x, 720.f / bgSize.y);

    titleText.setFont(font);
    titleText.setString("Item Shop");
    titleText.setCharacterSize(32);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(50, 20);

    // Load dan kelompokkan item
    for (const auto& item : shop->getAllItems()) {
        std::string type = item->getType();
        groupedItems[type].emplace_back(item, shop->getPrice(item->getId()), shop->getStock(item->getId()), &font);
        groupedItems["All"].emplace_back(item, shop->getPrice(item->getId()), shop->getStock(item->getId()), &font);
    }

    updateSidebar();
    updateDisplay();
}

void ShopGUI::updateDisplay() {
    itemCards.clear();

    if (selectedCategoryIndex < 0 || selectedCategoryIndex >= categories.size()) return;

    std::string selectedCategory = categories[selectedCategoryIndex];
    auto& items = groupedItems[selectedCategory];

    int totalPages = (items.size() + itemsPerPage - 1) / itemsPerPage;
    currentPage = std::min(currentPage, std::max(0, totalPages - 1));

    int startIndex = currentPage * itemsPerPage;
    int endIndex = std::min(startIndex + itemsPerPage, (int)items.size());

    float startX = 250.f;
    float startY = 80.f;
    float spacingX = 30.f;
    float spacingY = 30.f;
    float cardWidth = 250.f;
    float cardHeight = 120.f;
    int columns = 3;

    for (int i = startIndex; i < endIndex; ++i) {
        float x = startX + ((i - startIndex) % columns) * (cardWidth + spacingX);
        float y = startY + ((i - startIndex) / columns) * (cardHeight + spacingY);
        items[i].setPosition(x, y);
        items[i].setSelected(i == selectedIndex);
        itemCards.push_back(items[i]);
    }
}

void ShopGUI::updateSidebar() {
    categoryTexts.clear();
    float y = 80.f;
    for (size_t i = 0; i < categories.size(); ++i) {
        sf::Text t(categories[i], font, 20);
        t.setFillColor(i == selectedCategoryIndex ? sf::Color::Yellow : sf::Color::White);
        t.setPosition(30.f, y);
        y += 40.f;
        categoryTexts.push_back(t);
    }
}

void ShopGUI::renderSidebar(sf::RenderWindow& window) {
    for (const auto& text : categoryTexts)
        window.draw(text);
}

void ShopGUI::handleInput(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Down)
            selectedIndex = std::min(selectedIndex + 1, (int)itemCards.size() - 1);
        else if (event.key.code == sf::Keyboard::Up)
            selectedIndex = std::max(selectedIndex - 1, 0);
        else if (event.key.code == sf::Keyboard::Left && currentPage > 0)
            currentPage--, selectedIndex = 0;
        else if (event.key.code == sf::Keyboard::Right) {
            int maxPage = (groupedItems[categories[selectedCategoryIndex]].size() + itemsPerPage - 1) / itemsPerPage;
            if (currentPage < maxPage - 1)
                currentPage++, selectedIndex = 0;
        }

        updateDisplay();
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
        for (size_t i = 0; i < categoryTexts.size(); ++i) {
            if (categoryTexts[i].getGlobalBounds().contains(mousePos)) {
                selectedCategoryIndex = i;
                selectedIndex = 0;
                currentPage = 0;
                updateSidebar();
                updateDisplay();
                break;
            }
        }
    }
}

void ShopGUI::render(sf::RenderWindow& window) {
    window.draw(bgSprite);
    window.draw(titleText);

    renderSidebar(window);

    for (auto& card : itemCards)
        card.draw(window);

    int maxPage = (groupedItems[categories[selectedCategoryIndex]].size() + itemsPerPage - 1) / itemsPerPage;
    sf::Text pageText("Page " + std::to_string(currentPage + 1) + "/" + std::to_string(maxPage), font, 20);
    pageText.setFillColor(sf::Color::White);
    pageText.setPosition(880.f, 680.f);
    window.draw(pageText);
}

void ShopGUI::run(sf::RenderWindow& window) {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                return;
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                return;

            handleInput(event, window);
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