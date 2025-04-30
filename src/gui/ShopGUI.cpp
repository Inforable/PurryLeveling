#include "../../include/gui/ShopGUI.hpp"

ShopGUI::ShopGUI(Shop* shop) : shop(shop), selectedIndex(0), currentPage(0) {
    font.loadFromFile("assets/fonts/Silver.ttf");

    if (!bgTexture.loadFromFile("assets/shop/shop_bg.png")) {
        cerr << "Gagal memuat background shop" << endl;
    }
    bgSprite.setTexture(bgTexture);
    auto bgSize = bgTexture.getSize();
    bgSprite.setScale(1080.f / bgSize.x, 720.f / bgSize.y);

    titleText.setFont(font);
    titleText.setString("Item Shop");
    titleText.setCharacterSize(32);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(50, 20);

    // Group item berdasarkan kategori
    for (auto& id : ItemDatabase::getItemOrderbyLine()) {
        Item* item = ItemDatabase::getItem(id);
        if (!item) continue;

        string type = item->getType();
        groupedItems[type].emplace_back(item, shop->getPrice(id), shop->getStock(id), &font);
        groupedItems["All"].emplace_back(item, shop->getPrice(id), shop->getStock(id), &font);
    }

    updateSidebar();
    updateDisplay();
}

void ShopGUI::updateSidebar() {
    categoryTexts.clear();
    categoryRects.clear();

    float startY = 80.f;
    float spacingY = 40.f;

    for (size_t i = 0; i < categories.size(); ++i) {
        sf::Text t(categories[i], font, 22);
        t.setFillColor(i == selectedCategoryIndex ? sf::Color::Yellow : sf::Color::White);
        t.setPosition(30.f, startY + i * spacingY);
        categoryRects.push_back(t.getGlobalBounds());
        categoryTexts.push_back(t);
    }
}

void ShopGUI::updateDisplay() {
    itemCards.clear();

    if (selectedCategoryIndex < 0 || selectedCategoryIndex >= (int)categories.size()) return;

    string selectedCategory = categories[selectedCategoryIndex];
    auto& items = groupedItems[selectedCategory];

    int totalPages = (items.size() + itemsPerPage - 1) / itemsPerPage;
    currentPage = min(currentPage, max(0, totalPages - 1));

    int startIndex = currentPage * itemsPerPage;
    int endIndex = min(startIndex + itemsPerPage, (int)items.size());

    float startX = 250.f;
    float startY = 100.f;
    float spacingX = 30.f;
    float spacingY = 30.f;
    float cardWidth = 250.f;
    float cardHeight = 120.f;
    int columns = 3;

    for (int i = startIndex; i < endIndex; ++i) {
        float x = startX + ((i - startIndex) % columns) * (cardWidth + spacingX);
        float y = startY + ((i - startIndex) / columns) * (cardHeight + spacingY);
        groupedItems[selectedCategory][i].setPosition(x, y);
        groupedItems[selectedCategory][i].setSelected(i == selectedIndex);
        itemCards.push_back(groupedItems[selectedCategory][i]);
    }

    updateSidebar();
}

void ShopGUI::handleInput(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});

        // Klik pada sidebar
        for (size_t i = 0; i < categoryRects.size(); ++i) {
            if (categoryRects[i].contains(mousePos)) {
                selectedCategoryIndex = i;
                selectedIndex = 0;
                currentPage = 0;
                updateDisplay();
                return;
            }
        }

        // Klik pada item card
        for (size_t i = 0; i < itemCards.size(); ++i) {
            if (itemCards[i].getBounds().contains(mousePos)) {
                selectedIndex = i + currentPage * itemsPerPage;
                updateDisplay();
                return;
            }
        }
    }

    if (event.type == sf::Event::KeyPressed) {
        int maxIndex = (int)groupedItems[categories[selectedCategoryIndex]].size() - 1;
        if (event.key.code == sf::Keyboard::Down)
            selectedIndex = min(selectedIndex + 1, maxIndex);
        else if (event.key.code == sf::Keyboard::Up)
            selectedIndex = max(selectedIndex - 1, 0);
        else if (event.key.code == sf::Keyboard::Left && currentPage > 0) {
            currentPage--;
            selectedIndex = 0;
        }
        else if (event.key.code == sf::Keyboard::Right) {
            int maxPage = (maxIndex + itemsPerPage) / itemsPerPage;
            if (currentPage < maxPage - 1) {
                currentPage++;
                selectedIndex = 0;
            }
        }

        updateDisplay();
    }
}

void ShopGUI::renderSidebar(sf::RenderWindow& window) {
    for (auto& text : categoryTexts)
        window.draw(text);
}

void ShopGUI::render(sf::RenderWindow& window) {
    window.draw(bgSprite);
    window.draw(titleText);

    renderSidebar(window);

    for (auto& card : itemCards)
        card.draw(window);

    int maxPage = (groupedItems[categories[selectedCategoryIndex]].size() + itemsPerPage - 1) / itemsPerPage;
    sf::Text pageText("Page " + to_string(currentPage + 1) + "/" + to_string(maxPage), font, 20);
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