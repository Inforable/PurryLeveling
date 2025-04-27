#include "util/QuestManager.hpp"
#include "ConfirmationDialog.hpp"
#include <iostream>

QuestManager::QuestManager()
    : hoveredIndex(-1), listOffsetY(0.f) {
    if (!font.loadFromFile("assets/fonts/Silver.ttf"))
        std::cerr << "Error loading font" << std::endl;
    dialog = std::make_unique<ConfirmationDialog>(font);
}

void QuestManager::addQuest(const Quest& q) {
    questList.push_back(q);
    setupEntries();
}

Quest* QuestManager::findQuest(int questID) {
    for (auto& q : questList)
        if (q.getID() == questID)
            return &q;
    return nullptr;
}

void QuestManager::acceptQuest(int questID) {
    if (auto* q = findQuest(questID))
        q->setStatus(QuestStatus::Taken);
}

void QuestManager::completeQuest(int questID) {
    if (auto* q = findQuest(questID)) {
        if (q->isAllObjectivesComplete())
            q->setStatus(QuestStatus::Completed);
    }
}

void QuestManager::setupEntries() {
    entryBounds.clear();
    float y = 20.f;
    for (size_t i = 0; i < questList.size(); ++i) {
        entryBounds.emplace_back(10.f, y + listOffsetY, 200.f, 30.f);
        y += 40.f;
    }
}

void QuestManager::update(sf::RenderWindow& window) {
    auto mpos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
    hoveredIndex = -1;
    for (size_t i = 0; i < entryBounds.size(); ++i) {
        if (entryBounds[i].contains(mpos)) {
            hoveredIndex = (int)i;
            break;
        }
    }
}

void QuestManager::handleInput(const sf::Event& event, sf::RenderWindow& window) {
    if (dialog->isVisible()) {
        dialog->handleInput(event);
        return;
    }

    if (event.type == sf::Event::MouseButtonPressed && hoveredIndex >= 0) {
        int qid = questList[hoveredIndex].getID();
        dialog->show("Accept quest '" + questList[hoveredIndex].getName() + "'?", qid);
    }
}

void QuestManager::draw(sf::RenderWindow& window) {
    drawList(window);
    if (hoveredIndex >= 0)
        drawDetails(window, questList[hoveredIndex], 220.f, 20.f);
    if (dialog->isVisible())
        dialog->draw(window);
}

void QuestManager::drawList(sf::RenderWindow& window) {
    for (size_t i = 0; i < questList.size(); ++i) {
        sf::Text txt(questList[i].getName(), font, 18);
        txt.setPosition(entryBounds[i].left, entryBounds[i].top);
        if ((int)i == hoveredIndex)
            txt.setFillColor(sf::Color::Yellow);
        window.draw(txt);
    }
}

void QuestManager::drawDetails(sf::RenderWindow& window, const Quest& q, float x, float y) {
    // background
    sf::RectangleShape bg({300.f, 200.f});
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(bg);

    float ty = y + 10.f;
    auto drawLine = [&](const std::string& line){
        sf::Text t(line, font, 16);
        t.setPosition(x + 10.f, ty);
        window.draw(t);
        ty += 20.f;
    };

    drawLine("Name: " + q.getName());
    drawLine("Level: " + std::to_string(q.getLevel()));
    drawLine("Dungeon: " + q.getKey());
    drawLine("Desc: " + q.getDescription());
}