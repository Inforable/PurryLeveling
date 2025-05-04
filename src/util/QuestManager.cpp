#include "util/QuestManager.hpp"
#include "util/ConfirmationDialog.hpp"
#include <iostream>

QuestManager::QuestManager(sf::Font& font, int& qID)
    : hoveredIndex(-1), listOffsetY(0.f), font(font), lastSelectedQuest_(qID) {
    dialog = std::make_unique<ConfirmationDialog>(font);
}

void QuestManager::addQuest(const Quest& q) {
    questList.push_back(q);
    setupEntries();
}

Quest* QuestManager::findQuest(const int& questID) {
    for (auto& q : questList)
        if (q.getID() == questID)
            return &q;
    return nullptr;
}

void QuestManager::acceptQuest(int& questID) {
    for (auto& q : questList) {
        if (q.getStatus() == QuestStatus::Taken && q.getID() != questID) {
          if (q.hasEverCompleted())
            q.setStatus(QuestStatus::Completed);
          else
            q.setStatus(QuestStatus::NotTaken);
        }
    }
    

    if (auto* q = findQuest(questID)) {
        q->setStatus(QuestStatus::Taken);
        std::cout << "Quest: " << q->getName() << " accepted!" << std::endl;
        if (onSelect_) onSelect_(questID);
        lastSelectedQuest_ = questID;
    }
}

void QuestManager::completeQuest(int& questID) {
    if (auto* q = findQuest(questID)) {
        q->setStatus(QuestStatus::Completed);
        q->markEverCompleted();
        std::cout << "Quest: " << q->getName() << " completed!" << std::endl;
        if(auto* nQ = findQuest(questID + 1)) nQ->makeAvailable(); //make next quest available
        questID = 0; //reset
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
        if (dialog->isAccepted())
            acceptQuest(dialog->pendingQuestID);
        return;
    }

    if (event.type == sf::Event::MouseButtonPressed
        && hoveredIndex >= 0)
       {
            Quest& q = questList[hoveredIndex];

            if (q.getStatus() == QuestStatus::Taken)
                return;

            std::string prompt;
            if (q.getStatus() == QuestStatus::Completed)
                prompt = "Retake quest '" + q.getName() + "'?";
            else  // NotTaken
                prompt = "Accept quest '" + q.getName() + "'?";
    
            dialog->show(prompt, q.getID());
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
        if (questList[i].isAvailable())
        {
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

int& QuestManager::getLastSelectedQuest() {
    return lastSelectedQuest_;
}