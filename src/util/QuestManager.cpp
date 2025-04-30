#include "util/QuestManager.hpp"
#include "util/ConfirmationDialog.hpp"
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
    if (auto* q = findQuest(questID)) {
        q->setStatus(QuestStatus::Taken);
        cout << "Quest: " << q->getName() << " accepted!" << endl;
        if (onSelect_) onSelect_(questID);
        lastSelectedQuest_ = questID;
    }
}

void QuestManager::completeQuest(int questID) {
    if (auto* q = findQuest(questID)) {
        // if (q->isAllObjectivesComplete())
            q->setStatus(QuestStatus::Completed);
    }
}

void QuestManager::setupEntries() {
    entryBounds.clear();
    float y = 160.f;
    float x = 160.f;
    for (size_t i = 0; i < questList.size(); ++i) {
        entryBounds.emplace_back(x, y + listOffsetY, 200.f, 30.f);
        y += 70.f;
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
        if (dialog->isAccepted()) acceptQuest(dialog->pendingQuestID);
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
        drawDetails(window, questList[hoveredIndex], 520.f, 160.f);
    if (dialog->isVisible())
        dialog->draw(window);
}

void QuestManager::drawList(sf::RenderWindow& window) {
    for (size_t i = 0; i < questList.size(); ++i) {
        Textbox txt(28, Color::White, false);
        RectangleShape bg({300.f, 60.f});
        bg.setFillColor(sf::Color(0, 0, 0, 180));
        txt.setFont(font);
        txt.setText(questList[i].getName());
        txt.setPosition({entryBounds[i].left + 20, entryBounds[i].top + 10});
        bg.setPosition({entryBounds[i].left, entryBounds[i].top});
        if ((int)i == hoveredIndex) {
            txt.setColor(Color::Yellow);
            bg.setFillColor(sf::Color(40, 40, 40, 180));
        }
        if (questList[i].getStatus() == QuestStatus::Taken) txt.setColor(Color::Cyan);
        if (questList[i].getStatus() == QuestStatus::Completed) txt.setColor(Color::Green);
        window.draw(bg);
        txt.drawTo(window);
    }
}

void QuestManager::drawDetails(sf::RenderWindow& window, const Quest& q, float x, float y) {
    // background

    sf::RectangleShape bg({400.f, 250.f});
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(bg);

    float wrapWidth = 340.f;

    float ty = y + 20.f;
    auto drawLine = [&](const std::string& line){
        Textbox t(26, Color::White, false);
        t.setFont(font);
        t.setWrappedText(line, wrapWidth);
        t.setPosition({x + 20, ty});
        t.drawTo(window);
        ty += 30.f;
    };

    drawLine("Name: " + q.getName());
    drawLine("Level: " + std::to_string(q.getLevel()));
    drawLine("Dungeon: " + q.getKey());
    drawLine("Desc: " + q.getDescription());
}

void QuestManager::setOnQuestSelected(QuestSelectCallback cb) {
    onSelect_ = std::move(cb);
}

int QuestManager::getLastSelectedQuest() const {
    return lastSelectedQuest_;
}