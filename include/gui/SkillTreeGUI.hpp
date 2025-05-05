#ifndef _SKILL_TREE_GUI_HPP
#define _SKILL_TREE_GUI_HPP

#include <SFML/Graphics.hpp>
#include "skill/SkillTree.hpp"
#include "unit/character/Character.hpp"
#include <map>
#include <memory>

class SkillNodeGUI : public sf::Drawable {
private:
    std::string skillId;
    sf::CircleShape shape;
    sf::Text nameText;
    sf::Sprite iconSprite;
    sf::Vector2f position;
    float radius;

    // Visual states
    enum class NodeState {
        LOCKED,         // Not available yet (gray)
        AVAILABLE,      // Can be unlocked (yellow)
        UNLOCKED,       // Already unlocked (green)
        PATH_A,         // Branch A path (blue)
        PATH_B          // Branch B path (purple)
    };
    
    NodeState state;
    void updateVisuals();

public:
    SkillNodeGUI(const std::string& skillId, const sf::Vector2f& position, float radius = 25.f);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    bool contains(const sf::Vector2f& point) const;

    sf::Text& getNameText() { return nameText; }
    sf::CircleShape& getShape() { return shape; }
    sf::Sprite& getIconSprite() { return iconSprite; }
    
    void setState(NodeState state);
    void setLocked() { setState(NodeState::LOCKED); }
    void setAvailable() { setState(NodeState::AVAILABLE); }
    void setUnlocked() { setState(NodeState::UNLOCKED); }
    void setPathA() { setState(NodeState::PATH_A); }
    void setPathB() { setState(NodeState::PATH_B); }
    
    const std::string& getSkillId() const { return skillId; }
    const sf::Vector2f& getPosition() const { return position; }
    
    void loadTexture(const std::string& characterClass);
};

class SkillTreeGUI : public sf::Drawable {
private:
    SkillTree* skillTree;
    Character* character;
    std::map<std::string, SkillNodeGUI> nodeGUIs;
    std::vector<sf::VertexArray> connections;
    
    sf::Font font;
    sf::Text titleText;
    sf::Text pointsText;
    sf::Text skillInfoText;
    sf::RectangleShape background;
    sf::RectangleShape infoPanel;
    sf::Texture backgroundTexture;
    sf::RenderWindow* window = nullptr;
    
    std::string selectedSkillId;
    bool isVisible;
    
    void createNodeLayout();
    void updateConnections();
    void updateNodeStates();
    void updatePointsText();
    void updateSkillInfoText();
    void navigateSkillTree(const sf::Event& event);
    void drawToWindow();

public:
    SkillTreeGUI(SkillTree* skillTree, Character* character);
    void run(sf::RenderWindow& window);
    
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void handleEvent(const sf::Event& event, const sf::Vector2f& mousePos);
    void handleEventWithWindow(const sf::Event& event, sf::RenderWindow& window);
    
    void show() { isVisible = true; updateNodeStates(); }
    void hide() { isVisible = false; }
    bool getVisible() const { return isVisible; }
    
    void refresh() { updateNodeStates(); updatePointsText(); updateSkillInfoText(); }
};

#endif // _SKILL_TREE_GUI_HPP