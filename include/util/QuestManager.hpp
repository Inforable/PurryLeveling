#ifndef QUEST_MANAGER_HPP
#define QUEST_MANAGER_HPP

#include "quest/Quest.hpp"
#include "textbox/Textbox.hpp"
#include "ConfirmationDialog.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>

class QuestManager {
public:
    QuestManager(sf::Font& font, int& qID);

    using QuestSelectCallback = std::function<void(int questId)>;
    void setOnQuestSelected(QuestSelectCallback cb);
    int& getLastSelectedQuest();

    void addQuest(const Quest& q);
    void acceptQuest(int& questID);
    void completeQuest(int& questID);
    Quest* findQuest(const int& questID);
    void update(sf::RenderWindow& window);
    void handleInput(const sf::Event& event, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    
private:
    std::vector<Quest> questList;
    std::vector<sf::FloatRect> entryBounds;
    int hoveredIndex;

    sf::Font& font;
    float listOffsetY;

    QuestSelectCallback onSelect_;
    int& lastSelectedQuest_;

    std::unique_ptr<ConfirmationDialog> dialog;

    void setupEntries();
    void drawList(sf::RenderWindow& window);
    void drawDetails(sf::RenderWindow& window, const Quest& q, float x, float y);
};

#endif // QUEST_MANAGER_HPP