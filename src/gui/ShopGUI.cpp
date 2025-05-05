#include "../../include/gui/ShopGUI.hpp"

ShopGUI::ShopGUI(Shop* shop, Inventory* inventory) : shop(shop), selectedIndex(0), currentPage(0), inventory(inventory), inventoryGUI(font) {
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
    
    backText.setFont(font);
    backText.setString("Back");
    backText.setCharacterSize(24);
    backText.setFillColor(sf::Color::White);
    backText.setPosition(50.f, 660.f);
    backBounds = backText.getGlobalBounds();

    goldText.setFont(font);
    goldText.setCharacterSize(20);
    goldText.setFillColor(sf::Color::Yellow);
    goldText.setPosition(850.f, 20.f);
    goldText.setString("Gold: " + std::to_string(playerGold));

    buyText.setFont(font);
    buyText.setCharacterSize(24);
    buyText.setFillColor(sf::Color::White);
    buyText.setString("Buy");
    buyText.setPosition(880.f, 620.f);
    buyBounds = buyText.getGlobalBounds();

    notifText.setFont(font);
    notifText.setCharacterSize(20);
    notifText.setFillColor(sf::Color::Green);
    notifText.setPosition(400.f, 660.f); // notif muncul di bawah tengah

    quantityText.setFont(font);
    quantityText.setCharacterSize(20);
    quantityText.setFillColor(sf::Color::White);
    quantityText.setPosition(700.f, 660.f);

    plusButton.setFont(font);
    plusButton.setCharacterSize(24);
    plusButton.setString("+");
    plusButton.setPosition(750.f, 660.f);
    plusButton.setFillColor(sf::Color::White);
    plusBounds = plusButton.getGlobalBounds();

    minusButton.setFont(font);
    minusButton.setCharacterSize(24);
    minusButton.setString("-");
    minusButton.setPosition(670.f, 660.f);
    minusButton.setFillColor(sf::Color::White);
    minusBounds = minusButton.getGlobalBounds();

    sellText.setFont(font);
    sellText.setCharacterSize(24);
    sellText.setFillColor(sf::Color::White);
    sellText.setString("Sell");
    sellText.setPosition(960.f, 620.f);
    sellBounds = sellText.getGlobalBounds();

    // Group item berdasarkan kategori
    for (auto* item : shop->getAllItems()) {
        if (!item) continue;
    
        string name = item->getName();
        string type = item->getType();
    
        int price = shop->getPrice(name);
        int stock = shop->getStock(name);
    
        groupedItems[type].emplace_back(item, price, stock, &font);
        groupedItems["All"].emplace_back(item, price, stock, &font);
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
        int localIdx = i - startIndex;
        float x = startX + (localIdx % columns) * (cardWidth + spacingX);
        float y = startY + (localIdx / columns) * (cardHeight + spacingY);
        auto& card = items[i];
        card.setPosition(x, y);
        card.setSelected(localIdx == selectedLocalIndex);
        card.updateStock(shop->getStock(card.getItemName()));
        itemCards.push_back(card);
    }

    updateSidebar();
}

void ShopGUI::handleInput(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});

        for (size_t i = 0; i < categoryRects.size(); ++i) {
            if (categoryRects[i].contains(mousePos)) {
                selectedCategoryIndex = i;
                selectedIndex = 0;
                currentPage = 0;
                updateDisplay();
                return;
            }
        }

        if (backBounds.contains(mousePos)) {
            shouldExit = true;
            return;
        }

        if (buyBounds.contains(mousePos)) {
            Buy();
            return;
        }

        if (sellBounds.contains(mousePos)) {
            isSellingMode = !isSellingMode;
            selectedIndex = 0;
            notifText.setString(isSellingMode ? "Select an item to sell" : "Sell mode cancelled");
            notifText.setFillColor(sf::Color::Cyan);
            showNotif = true;
            notifClock.restart();
            return;
        }

        if (plusBounds.contains(mousePos)) {
            const std::string& cat = categories[selectedCategoryIndex];
            auto& items = groupedItems[cat];
            int localIndex = selectedIndex - currentPage * itemsPerPage;
            if (localIndex >= 0 && localIndex < (int)items.size()) {
                int stock = shop->getStock(items[localIndex].getItemName());
                if (buyQuantity < stock)
                    buyQuantity++;
            }
            return;
        }
        
        if (minusBounds.contains(mousePos)) {
            if (buyQuantity > 1)
                buyQuantity--;
            return;
        }

        if (isSellingMode) {
            for (const auto& clickable : inventoryGUI.clickables_) {
                if (clickable.bounds.contains(mousePos)) {
                    if (inventory->isItemEquipped(clickable.item)) {
                        notifText.setString("Cannot sell equipped item!");
                        notifText.setFillColor(sf::Color::Red);
                    } else {
                        Sell(clickable.item, buyQuantity);
                        notifText.setString("Sold: " + clickable.item->getName());
                        notifText.setFillColor(sf::Color::Green);
                        isSellingMode = false;
                        updateDisplay();
                    }
                    showNotif = true;
                    notifClock.restart();
                    return;
                }
            }
        }

        for (size_t i = 0; i < itemCards.size(); ++i) {
            if (itemCards[i].getBounds().contains(mousePos)) {
                selectedLocalIndex = i;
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
    window.draw(backText);

    window.draw(buyText);
    if (showNotif && notifClock.getElapsedTime().asSeconds() < 2.f) {
        window.draw(notifText);
    } else {
        showNotif = false;
    }

    window.draw(goldText);

    quantityText.setString("x" + std::to_string(buyQuantity));
    window.draw(quantityText);
    window.draw(plusButton);
    window.draw(minusButton);
    window.draw(sellText);
    if (isSellingMode) {
        inventoryGUI.draw(window, *inventory);
    }
}

void ShopGUI::run(sf::RenderWindow& window) {
    while (window.isOpen() && !shouldExit) {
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

void runShop(sf::RenderWindow& window, ItemDatabase& itemDB, Shop& shop, Inventory& inv) {
    ShopGUI gui(&shop, &inv);
    gui.run(window);
}

void ShopGUI::Buy() {
    const std::string& selectedCategory = categories[selectedCategoryIndex];
    auto& items = groupedItems[selectedCategory];

    int index = currentPage * itemsPerPage + selectedLocalIndex;
    if (index < 0 || index >= (int)items.size()) return;

    ItemCardShop& card = items[index];
    std::string itemName = card.getItem()->getName();

    int price = shop->getPrice(itemName) * buyQuantity;
    int stock = shop->getStock(itemName);

    if (price > playerGold) {
        notifText.setString("Not enough gold!");
        notifText.setFillColor(sf::Color::Red);
    } else if (stock < buyQuantity) {
        notifText.setString("Not enough stock!");
        notifText.setFillColor(sf::Color::Red);
    } else {
        playerGold -= price;
        shop->buyItem(itemName, buyQuantity);

        bool added = inventory->addItemToBackpack(card.getItem(), buyQuantity);
        if (!added) {
            notifText.setString("Failed to add item to inventory.");
            notifText.setFillColor(sf::Color::Red);
            playerGold += price;
            shop->buyItem(itemName, -buyQuantity);
        } else {
            notifText.setString("Bought x" + std::to_string(buyQuantity) + ": " + itemName);
            notifText.setFillColor(sf::Color::Green);
            goldText.setString("Gold: " + std::to_string(playerGold));
        }

        updateDisplay();
    }

    showNotif = true;
    notifClock.restart();
}

void ShopGUI::Sell(Item* item, int quantity) {
    if (!item || quantity <= 0) return;

    if (inventory->isItemEquipped(item)) {
        notifText.setString("Cannot sell equipped item!");
        notifText.setFillColor(sf::Color::Red);
        showNotif = true;
        notifClock.restart();
        return;
    }

    int price = shop->getSellPrice(item->getName()) * quantity;
    if (price <= 0) {
        notifText.setString("Cannot sell this item!");
        notifText.setFillColor(sf::Color::Red);
    } else {
        if (inventory->removeItemFromBackpack(item, quantity)) {
            playerGold += price;
            notifText.setString("Sold x" + std::to_string(quantity) + ": " + item->getName());
            notifText.setFillColor(sf::Color::Green);
            goldText.setString("Gold: " + std::to_string(playerGold));
        } else {
            notifText.setString("Failed to remove item from inventory.");
            notifText.setFillColor(sf::Color::Red);
        }
    }

    showNotif = true;
    notifClock.restart();
}