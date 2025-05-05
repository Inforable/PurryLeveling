#include "gui/SkillTreeGUI.hpp"
#include <iostream>
#include <sstream>
#include <limits>

// SkillNodeGUI Implementation
SkillNodeGUI::SkillNodeGUI(const std::string& skillId, const sf::Vector2f& position, float radius)
    : skillId(skillId), position(position), radius(radius), state(NodeState::LOCKED) {
    
    // Setup circle shape
    getShape().setRadius(radius);
    getShape().setOrigin(radius, radius);
    getShape().setPosition(position);
    
    // Setup text
    nameText.setString(skillId);
    nameText.setCharacterSize(14);
    nameText.setFillColor(sf::Color::White);
    
    // Initial visual state
    updateVisuals();
}

void SkillTreeGUI::run(sf::RenderWindow& window) {
    // Set up background
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("assets/images/background/skill_tree_bg.png")) {
        // Fallback if specific background not found
        bgTexture.loadFromFile("assets/images/background/main-menu-bg.png");
    }
    
    sf::Sprite bgSprite(bgTexture);
    auto imgSize = bgTexture.getSize();
    float scale = std::max(window.getSize().x / (float)imgSize.x, window.getSize().y / (float)imgSize.y);
    bgSprite.setScale(scale, scale);
    bgSprite.setPosition((window.getSize().x - imgSize.x * scale) * .5f,
                         (window.getSize().y - imgSize.y * scale) * .5f);
    
    // Show the skill tree
    show();
    
    // Help text
    sf::Text helpText("Navigate with arrow keys, SPACE to unlock, ESC to exit", font, 14);
    helpText.setFillColor(sf::Color::White);
    helpText.setPosition(10.f, window.getSize().y - 30.f);
    
    // Main skill tree loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                // Exit skill tree
                return;
            }
            
            // Pass the window to the handleEventWithWindow method
            handleEventWithWindow(event, window);
        }
        
        // Draw everything
        window.clear();
        window.draw(bgSprite);
        window.draw(*this);
        window.draw(helpText);
        window.display();
    }
}

void SkillTreeGUI::handleEventWithWindow(const sf::Event& event, sf::RenderWindow& window) {
    if (!isVisible) return;
    
    if (event.type == sf::Event::KeyPressed) {
        // Define center coordinates for dialogs
        float centerX = window.getSize().x / 2.f;
        float centerY = window.getSize().y / 2.f;
        
        // Store window reference for the SPACE key dialog handling
        // Now navigateSkillTree can access the window
        this->window = &window;
        
        // Use the existing navigation logic
        navigateSkillTree(event);
        
        // Reset window reference
        this->window = nullptr;
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        // Handle mouse clicks
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);
        handleEvent(event, worldPos);
    }
}

void SkillTreeGUI::drawToWindow() {
    if (window) {
        sf::RenderStates states = sf::RenderStates::Default;
        window->draw(*this, states);
    }
}

void SkillNodeGUI::updateVisuals() {
    // Set the base shape to be mostly transparent
    getShape().setFillColor(sf::Color(50, 50, 50, 100));
    
    switch (state) {
        case NodeState::LOCKED:
            // Make both the shape and icon semi-transparent
            getShape().setOutlineColor(sf::Color(100, 100, 100));
            if (iconSprite.getTexture() != nullptr) {
                iconSprite.setColor(sf::Color(255, 255, 255, 100)); // Faded icon
            }
            break;
            
        case NodeState::AVAILABLE:
            getShape().setOutlineColor(sf::Color(200, 200, 0));
            if (iconSprite.getTexture() != nullptr) {
                iconSprite.setColor(sf::Color(255, 255, 200, 200)); // Slightly yellow tint
            }
            break;
            
        case NodeState::UNLOCKED:
            getShape().setOutlineColor(sf::Color(0, 255, 0));
            if (iconSprite.getTexture() != nullptr) {
                iconSprite.setColor(sf::Color(255, 255, 255, 255)); // Full brightness
            }
            break;
            
        case NodeState::PATH_A:
            getShape().setOutlineColor(sf::Color(50, 50, 255));
            if (iconSprite.getTexture() != nullptr) {
                iconSprite.setColor(sf::Color(200, 200, 255, 255)); // Blue tint
            }
            break;
            
        case NodeState::PATH_B:
            getShape().setOutlineColor(sf::Color(255, 50, 255));
            if (iconSprite.getTexture() != nullptr) {
                iconSprite.setColor(sf::Color(255, 200, 255, 255)); // Purple tint
            }
            break;
    }
    
    getShape().setOutlineThickness(2.f);
}

void SkillNodeGUI::setState(NodeState state) {
    this->state = state;
    updateVisuals();
}

void SkillNodeGUI::loadTexture(const std::string& characterClass) {
    // Load the skill icon
    std::string imagePath = "assets/images/unit/character/" + characterClass + "/skill/" + skillId + ".png";
    static std::map<std::string, sf::Texture> textureCache;
    
    // Check if texture is already in cache
    if (textureCache.find(imagePath) == textureCache.end()) {
        sf::Texture texture;
        if (texture.loadFromFile(imagePath)) {
            textureCache[imagePath] = texture;
        } else {
            std::cerr << "Failed to load skill icon: " << imagePath << std::endl;
            return;
        }
    }
    
    iconSprite.setTexture(textureCache[imagePath]);
    
    // Scale and center the sprite
    float scale = (radius * 1.8f) / std::max(textureCache[imagePath].getSize().x, textureCache[imagePath].getSize().y);
    iconSprite.setScale(scale, scale);
    iconSprite.setOrigin(textureCache[imagePath].getSize().x / 2.f, textureCache[imagePath].getSize().y / 2.f);
    iconSprite.setPosition(position);
    
    // Set initial transparency based on state
    updateVisuals();
}

void SkillNodeGUI::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(shape, states);
    
    // If there's an icon sprite, draw it
    if (iconSprite.getTexture() != nullptr) {
        target.draw(iconSprite, states);
    } else {
        // Otherwise fall back to text
        target.draw(nameText, states);
    }
}

bool SkillNodeGUI::contains(const sf::Vector2f& point) const {
    float dx = point.x - position.x;
    float dy = point.y - position.y;
    return (dx * dx + dy * dy) <= (radius * radius);
}

// SkillTreeGUI Implementation
SkillTreeGUI::SkillTreeGUI(SkillTree* skillTree, Character* character)
    : skillTree(skillTree), character(character), isVisible(false), selectedSkillId("") {
    
    // Load font
    if (!font.loadFromFile("assets/fonts/DejaVuSans.ttf")) {
        std::cerr << "Failed to load font for SkillTreeGUI" << std::endl;
    }
    
    // Setup texts
    titleText.setFont(font);
    titleText.setString("Skill Tree - " + skillTree->GetCharacterClass());
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(50.f, 30.f);
    
    pointsText.setFont(font);
    pointsText.setCharacterSize(18);
    pointsText.setFillColor(sf::Color::Yellow);
    pointsText.setPosition(50.f, 70.f);
    
    skillInfoText.setFont(font);
    skillInfoText.setCharacterSize(16);
    skillInfoText.setFillColor(sf::Color::White);
    skillInfoText.setPosition(520.f, 120.f);
    
    // Setup panels
    background.setSize(sf::Vector2f(800.f, 600.f));
    background.setFillColor(sf::Color(20, 20, 50, 240));
    
    infoPanel.setSize(sf::Vector2f(280.f, 400.f));
    infoPanel.setPosition(500.f, 100.f);
    infoPanel.setFillColor(sf::Color(40, 40, 70, 200));
    infoPanel.setOutlineColor(sf::Color(100, 100, 150));
    infoPanel.setOutlineThickness(2.f);
    
    // Try to load background texture
    if (backgroundTexture.loadFromFile("assets/images/skilltree_background.png")) {
        background.setTexture(&backgroundTexture);
    }
    
    // Create nodes based on skill tree data
    createNodeLayout();
    updateNodeStates();
    updatePointsText();
}

void SkillTreeGUI::createNodeLayout() {
  // Create a more structured, linear tree layout
  const float centerX = 400.f;
  const float startY = 100.f;
  const float horizontalSpacing = 150.f;
  const float verticalSpacing = 80.f;
  
  // Main skill line down the center
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("1"),
                  std::forward_as_tuple("1", sf::Vector2f(centerX, startY)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("2"),
                  std::forward_as_tuple("2", sf::Vector2f(centerX, startY + verticalSpacing)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("3"),
                  std::forward_as_tuple("3", sf::Vector2f(centerX, startY + 2 * verticalSpacing)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("4"),
                  std::forward_as_tuple("4", sf::Vector2f(centerX, startY + 3 * verticalSpacing)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("5"),
                  std::forward_as_tuple("5", sf::Vector2f(centerX, startY + 4 * verticalSpacing), 35.f));
  
  // Left branch for x.1 nodes
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("1.1"),
                  std::forward_as_tuple("1.1", sf::Vector2f(centerX - horizontalSpacing, startY)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("2.1"),
                  std::forward_as_tuple("2.1", sf::Vector2f(centerX - horizontalSpacing, startY + verticalSpacing)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("3.1"),
                  std::forward_as_tuple("3.1", sf::Vector2f(centerX - horizontalSpacing, startY + 2 * verticalSpacing)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("4.1"),
                  std::forward_as_tuple("4.1", sf::Vector2f(centerX - horizontalSpacing, startY + 3 * verticalSpacing)));
  
  // A/B specializations for tier 1
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("1A"),
                  std::forward_as_tuple("1A", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY - 40.f)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("1B"),
                  std::forward_as_tuple("1B", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + 40.f)));
  
  // A/B specializations for tier 2
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("2A"),
                  std::forward_as_tuple("2A", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + verticalSpacing - 40.f)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("2B"),
                  std::forward_as_tuple("2B", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + verticalSpacing + 40.f)));
  
  // A/B specializations for tier 3
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("3A"),
                  std::forward_as_tuple("3A", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + 2 * verticalSpacing - 40.f)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("3B"),
                  std::forward_as_tuple("3B", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + 2 * verticalSpacing + 40.f)));
  
  // A/B specializations for tier 4
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("4A"),
                  std::forward_as_tuple("4A", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + 3 * verticalSpacing - 40.f)));
  
  nodeGUIs.emplace(std::piecewise_construct,
                  std::forward_as_tuple("4B"),
                  std::forward_as_tuple("4B", sf::Vector2f(centerX - horizontalSpacing - 70.f, startY + 3 * verticalSpacing + 40.f)));
  
  // Set up font and load textures for all nodes
  for (auto& pair : nodeGUIs) {
      auto& nodeGUI = pair.second;
      nodeGUI.getNameText().setFont(font);
      
      // Center text
      sf::FloatRect textBounds = nodeGUI.getNameText().getLocalBounds();
      nodeGUI.getNameText().setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
      nodeGUI.getNameText().setPosition(nodeGUI.getPosition());
      
      // Load the skill icon
      nodeGUI.loadTexture(skillTree->GetCharacterClass());
  }
  
  updateConnections();
  
  // Initially select the first skill node
  selectedSkillId = "1"; // Start with the passive skill
  updateSkillInfoText();
}

void SkillTreeGUI::updateConnections() {
  connections.clear();
  
  // Define the connections based on your structure
  std::vector<std::pair<std::string, std::string>> connectionPairs = {
      // Main skill path
      {"1", "2"}, {"2", "3"}, {"3", "4"}, {"4", "5"},
      
      // Connections to .1 nodes
      {"1", "1.1"}, {"2", "2.1"}, {"3", "3.1"}, {"4", "4.1"},
      
      // Connections to A/B specializations
      {"1.1", "1A"}, {"1.1", "1B"},
      {"2.1", "2A"}, {"2.1", "2B"},
      {"3.1", "3A"}, {"3.1", "3B"},
      {"4.1", "4A"}, {"4.1", "4B"}
  };
  
  // Create visual connections
  for (const auto& [from, to] : connectionPairs) {
      auto fromIt = nodeGUIs.find(from);
      auto toIt = nodeGUIs.find(to);
      
      if (fromIt != nodeGUIs.end() && toIt != nodeGUIs.end()) {
          sf::VertexArray line(sf::Lines, 2);
          line[0].position = fromIt->second.getPosition();
          line[1].position = toIt->second.getPosition();
          
          // Color based on unlock status
          sf::Color lineColor = sf::Color(100, 100, 100, 150);
          if (skillTree->IsSkillUnlocked(from)) {
              if (skillTree->IsSkillUnlocked(to)) {
                  // Both nodes are unlocked: green line
                  lineColor = sf::Color(0, 255, 0, 200);
              } else if (skillTree->CanUnlockSkill(to, *character) == 1) {
                  // Can unlock destination: yellow line
                  lineColor = sf::Color(255, 255, 0, 200);
              } else {
                  // Source unlocked but can't unlock destination: light gray
                  lineColor = sf::Color(150, 150, 150, 200);
              }
          }
          
          line[0].color = lineColor;
          line[1].color = lineColor;
          connections.push_back(line);
      }
  }
  
  // Add exclusion lines (dashed lines between mutually exclusive nodes)
  std::vector<std::pair<std::string, std::string>> exclusionPairs = {
      {"1A", "1B"}, {"2A", "2B"}, {"3A", "3B"}, {"4A", "4B"}
  };
  
  for (const auto& [a, b] : exclusionPairs) {
      auto aIt = nodeGUIs.find(a);
      auto bIt = nodeGUIs.find(b);
      
      if (aIt != nodeGUIs.end() && bIt != nodeGUIs.end()) {
          // Create a dashed line between mutually exclusive nodes
          sf::Vector2f posA = aIt->second.getPosition();
          sf::Vector2f posB = bIt->second.getPosition();
          sf::Vector2f diff = posB - posA;
          float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
          sf::Vector2f dir = diff / length;
          
          // Draw dashed line segments
          const int numDashes = 8;
          const float dashLength = length / (numDashes * 2);
          
          for (int i = 0; i < numDashes; i++) {
              sf::VertexArray dash(sf::Lines, 2);
              float startPos = i * dashLength * 2;
              
              dash[0].position = posA + dir * startPos;
              dash[1].position = posA + dir * (startPos + dashLength);
              
              // Red dashed line for exclusions
              sf::Color dashColor = sf::Color(255, 0, 0, 150);
              dash[0].color = dashColor;
              dash[1].color = dashColor;
              
              connections.push_back(dash);
          }
      }
  }
}

void SkillTreeGUI::navigateSkillTree(const sf::Event& event) {
  if (event.type != sf::Event::KeyPressed) return;

  if (!window) return;
  
  float centerX = window->getSize().x / 2.f;
  float centerY = window->getSize().y / 2.f;

  if (selectedSkillId.empty() && !nodeGUIs.empty()) {
      // If nothing is selected, select the first node
      selectedSkillId = "1";
      updateNodeStates();
      updateSkillInfoText();
      return;
  }
  
  // Define navigation paths between nodes
  std::map<std::string, std::map<sf::Keyboard::Key, std::string>> navigationMap = {
      // Tier 1 navigation
      {"1", {
          {sf::Keyboard::Down, "2"},
          {sf::Keyboard::Left, "1.1"}
      }},
      {"1.1", {
          {sf::Keyboard::Right, "1"},
          {sf::Keyboard::Up, "1A"},
          {sf::Keyboard::Down, "1B"}
      }},
      {"1A", {
          {sf::Keyboard::Down, "1.1"},
          {sf::Keyboard::Right, "1"}
      }},
      {"1B", {
          {sf::Keyboard::Up, "1.1"},
          {sf::Keyboard::Right, "1"}
      }},
      
      // Tier 2 navigation
      {"2", {
          {sf::Keyboard::Up, "1"},
          {sf::Keyboard::Down, "3"},
          {sf::Keyboard::Left, "2.1"}
      }},
      {"2.1", {
          {sf::Keyboard::Right, "2"},
          {sf::Keyboard::Up, "2A"},
          {sf::Keyboard::Down, "2B"},
          {sf::Keyboard::Left, "1.1"}
      }},
      {"2A", {
          {sf::Keyboard::Down, "2.1"},
          {sf::Keyboard::Right, "2"},
          {sf::Keyboard::Up, "1A"}
      }},
      {"2B", {
          {sf::Keyboard::Up, "2.1"},
          {sf::Keyboard::Right, "2"},
          {sf::Keyboard::Down, "3A"}
      }},
      
      // Tier 3 navigation
      {"3", {
          {sf::Keyboard::Up, "2"},
          {sf::Keyboard::Down, "4"},
          {sf::Keyboard::Left, "3.1"}
      }},
      {"3.1", {
          {sf::Keyboard::Right, "3"},
          {sf::Keyboard::Up, "3A"},
          {sf::Keyboard::Down, "3B"},
          {sf::Keyboard::Left, "2.1"}
      }},
      {"3A", {
          {sf::Keyboard::Down, "3.1"},
          {sf::Keyboard::Right, "3"},
          {sf::Keyboard::Up, "2B"}
      }},
      {"3B", {
          {sf::Keyboard::Up, "3.1"},
          {sf::Keyboard::Right, "3"},
          {sf::Keyboard::Down, "4A"}
      }},
      
      // Tier 4 navigation
      {"4", {
          {sf::Keyboard::Up, "3"},
          {sf::Keyboard::Down, "5"},
          {sf::Keyboard::Left, "4.1"}
      }},
      {"4.1", {
          {sf::Keyboard::Right, "4"},
          {sf::Keyboard::Up, "4A"},
          {sf::Keyboard::Down, "4B"},
          {sf::Keyboard::Left, "3.1"}
      }},
      {"4A", {
          {sf::Keyboard::Down, "4.1"},
          {sf::Keyboard::Right, "4"},
          {sf::Keyboard::Up, "3B"}
      }},
      {"4B", {
          {sf::Keyboard::Up, "4.1"},
          {sf::Keyboard::Right, "4"}
      }},
      
      // Tier 5 (godlike) navigation
      {"5", {
          {sf::Keyboard::Up, "4"}
      }}
  };
  
  // Get the next node based on key press
  auto currentNavMap = navigationMap.find(selectedSkillId);
  if (currentNavMap != navigationMap.end()) {
      auto nextNodeIt = currentNavMap->second.find(event.key.code);
      if (nextNodeIt != currentNavMap->second.end()) {
          // Valid navigation key pressed
          selectedSkillId = nextNodeIt->second;
          updateNodeStates();
          updateSkillInfoText();
          return;
      }
  }
  
  // Handle unlock with space bar
  if (event.key.code == sf::Keyboard::Space) {
    // Get the unlock status code
    int unlockStatus = skillTree->CanUnlockSkill(selectedSkillId, *character);
    
    // Create dialog variables
    sf::RectangleShape dialogBox;
    sf::Text dialogText;
    sf::Text confirmText;
    bool showingDialog = true;
    bool isConfirmation = false;
    sf::Clock dialogTimer;
    sf::FloatRect textBounds;
    
    switch (unlockStatus) {
        case 1: // Can be unlocked
            // Show confirmation dialog
            isConfirmation = true;
            dialogBox.setSize(sf::Vector2f(400.f, 150.f));
            dialogBox.setFillColor(sf::Color(30, 30, 60, 230));
            dialogBox.setOutlineColor(sf::Color(100, 100, 200));
            dialogBox.setOutlineThickness(2.f);
            dialogBox.setPosition(centerX - 200.f, centerY - 75.f);
            
            dialogText.setFont(font);
            dialogText.setString("Are you sure you want to unlock this skill?\nYou cannot use your older skill!");
            dialogText.setCharacterSize(18);
            dialogText.setFillColor(sf::Color::White);
            
            // Center the text in the dialog box
            textBounds = dialogText.getLocalBounds();
            dialogText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
            dialogText.setPosition(centerX, centerY - 30.f);
            
            confirmText.setFont(font);
            confirmText.setString("Press ENTER to confirm, ESC to cancel");
            confirmText.setCharacterSize(14);
            confirmText.setFillColor(sf::Color::Yellow);
            confirmText.setPosition(centerX - 120.f, centerY + 30.f);
            
            // Start confirmation dialog loop
            while (showingDialog) {
                sf::Event dialogEvent;
                while (window->pollEvent(dialogEvent)) {
                    if (dialogEvent.type == sf::Event::KeyPressed) {
                        if (dialogEvent.key.code == sf::Keyboard::Return) {
                            // Confirmed - try to unlock
                            if (skillTree->UnlockSkill(selectedSkillId, *character)) {
                                // Show success message
                                isConfirmation = false;
                                dialogText.setString("Success!");
                                dialogText.setFillColor(sf::Color::Green);
                                textBounds = dialogText.getLocalBounds();
                                dialogText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
                                dialogText.setPosition(centerX, centerY);
                                
                                confirmText.setString("");
                                
                                // Set timer for auto-dismiss
                                dialogTimer.restart();
                                
                                // Redraw everything with success message
                                window->clear();
                                drawToWindow(); // Draw normal GUI
                                window->draw(dialogBox);
                                window->draw(dialogText);
                                window->display();
                                
                                // Wait for 1.5 seconds
                                sf::sleep(sf::seconds(1.5f));
                                showingDialog = false;
                                
                                // Update the skill tree visuals
                                updateNodeStates();
                                updatePointsText();
                                updateSkillInfoText();
                            }
                            else {
                                // Some error occurred during unlock
                                isConfirmation = false;
                                dialogText.setString("Failed to unlock skill!");
                                dialogText.setFillColor(sf::Color::Red);
                                textBounds = dialogText.getLocalBounds();
                                dialogText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
                                dialogText.setPosition(centerX, centerY);
                                confirmText.setString("Press any key to continue");
                                
                                // Redraw
                                window->clear();
                                drawToWindow(); // Draw normal GUI
                                window->draw(dialogBox);
                                window->draw(dialogText);
                                window->draw(confirmText);
                                window->display();
                                
                                // Wait for key press
                                bool waiting = true;
                                while (waiting) {
                                    sf::Event waitEvent;
                                    while (window->pollEvent(waitEvent)) {
                                        if (waitEvent.type == sf::Event::KeyPressed) {
                                            waiting = false;
                                            showingDialog = false;
                                        }
                                    }
                                }
                            }
                        }
                        else if (dialogEvent.key.code == sf::Keyboard::Escape) {
                            // Cancelled
                            showingDialog = false;
                        }
                    }
                    else if (dialogEvent.type == sf::Event::Closed) {
                        window->close();
                        return;
                    }
                }
                
                // Draw dialog while waiting for input
                if (showingDialog && isConfirmation) {
                    window->clear();
                    drawToWindow(); // Draw normal GUI
                    window->draw(dialogBox);
                    window->draw(dialogText);
                    window->draw(confirmText);
                    window->display();
                }
            }
            break;
            
        case 2: // Already unlocked
            // No action needed, skill is already unlocked
            break;
            
        case 3: // Parent/prerequisite not unlocked
            // Show error message
            dialogBox.setSize(sf::Vector2f(400.f, 150.f));
            dialogBox.setFillColor(sf::Color(60, 30, 30, 230));
            dialogBox.setOutlineColor(sf::Color(200, 100, 100));
            dialogBox.setOutlineThickness(2.f);
            dialogBox.setPosition(centerX - 200.f, centerY - 75.f);
            
            dialogText.setFont(font);
            dialogText.setString("Cannot unlock: Missing prerequisites!");
            dialogText.setCharacterSize(18);
            dialogText.setFillColor(sf::Color::Red);
            
            // Center the text in the dialog box
            textBounds = dialogText.getLocalBounds();
            dialogText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
            dialogText.setPosition(centerX, centerY - 20.f);
            
            confirmText.setFont(font);
            confirmText.setString("Press any key to continue");
            confirmText.setCharacterSize(14);
            confirmText.setFillColor(sf::Color::Yellow);
            confirmText.setPosition(centerX - 90.f, centerY + 20.f);
            
            // Draw error dialog
            window->clear();
            drawToWindow(); // Draw normal GUI
            window->draw(dialogBox);
            window->draw(dialogText);
            window->draw(confirmText);
            window->display();
            
            // Wait for key press
            {
                bool waiting = true;
                while (waiting) {
                    sf::Event waitEvent;
                    while (window->pollEvent(waitEvent)) {
                        if (waitEvent.type == sf::Event::KeyPressed) {
                            waiting = false;
                        }
                        else if (waitEvent.type == sf::Event::Closed) {
                            window->close();
                            return;
                        }
                    }
                }
            }
            break;
            
        case 4: // Not enough mastery/skill points
            // Show error message
            dialogBox.setSize(sf::Vector2f(400.f, 150.f));
            dialogBox.setFillColor(sf::Color(60, 30, 30, 230));
            dialogBox.setOutlineColor(sf::Color(200, 100, 100));
            dialogBox.setOutlineThickness(2.f);
            dialogBox.setPosition(centerX - 200.f, centerY - 75.f);
            
            dialogText.setFont(font);
            dialogText.setString("Cannot unlock: Not enough skill points!");
            dialogText.setCharacterSize(18);
            dialogText.setFillColor(sf::Color::Red);
            
            // Center the text in the dialog box
            textBounds = dialogText.getLocalBounds();
            dialogText.setOrigin(textBounds.width / 2.f, textBounds.height / 2.f);
            dialogText.setPosition(centerX, centerY - 20.f);
            
            confirmText.setFont(font);
            confirmText.setString("Press any key to continue");
            confirmText.setCharacterSize(14);
            confirmText.setFillColor(sf::Color::Yellow);
            confirmText.setPosition(centerX - 90.f, centerY + 20.f);
            
            // Draw error dialog
            window->clear();
            drawToWindow(); // Draw normal GUI
            window->draw(dialogBox);
            window->draw(dialogText);
            window->draw(confirmText);
            window->display();
            
            // Wait for key press
            {
                bool waiting = true;
                while (waiting) {
                    sf::Event waitEvent;
                    while (window->pollEvent(waitEvent)) {
                        if (waitEvent.type == sf::Event::KeyPressed) {
                            waiting = false;
                        }
                        else if (waitEvent.type == sf::Event::Closed) {
                            window->close();
                            return;
                        }
                    }
                }
            }
          break;
        }
    }
}

void SkillTreeGUI::updateNodeStates() {
    for (auto& [id, nodeGUI] : nodeGUIs) {
        if (skillTree->IsSkillUnlocked(id)) {
            // Check if this is a specialized skill (A or B path)
            if (id.back() == 'A') {
                nodeGUI.setPathA();
            } else if (id.back() == 'B') {
                nodeGUI.setPathB();
            } else {
                nodeGUI.setUnlocked();
            }
        } else if (skillTree->CanUnlockSkill(id, *character) == 1) {
            nodeGUI.setAvailable();
        } else {
            nodeGUI.setLocked();
        }
        
        // Highlight the selected node
        if (id == selectedSkillId) {
            nodeGUI.getShape().setOutlineThickness(4.f);
            nodeGUI.getShape().setOutlineColor(sf::Color::White);
        } else {
            nodeGUI.getShape().setOutlineThickness(2.f);
        }
    }
    
    updateConnections();
}

void SkillTreeGUI::updatePointsText() {
    pointsText.setString("Skill Points: " + std::to_string(character->getMastery()));
}

void SkillTreeGUI::updateSkillInfoText() {
    if (selectedSkillId.empty()) {
        skillInfoText.setString("Select a skill to view details");
        return;
    }
    
    const SkillNode* node = skillTree->GetSkillNode(selectedSkillId);
    if (!node) {
        skillInfoText.setString("Skill not found: " + selectedSkillId);
        return;
    }
    
    std::shared_ptr<Skill> skill = node->GetSkillEffect();
    if (!skill) {
        skillInfoText.setString("No skill effect defined for: " + selectedSkillId);
        return;
    }
    
    std::stringstream ss;
    ss << "Skill: " << selectedSkillId << "\n\n";
    ss << "Name: " << skill->getName() << "\n\n";
    ss << "Cost: " << node->GetMasteryCost() << " points\n\n";
    ss << "Description:\n" << skill->getDescription() << "\n\n";
    
    if (skillTree->IsSkillUnlocked(selectedSkillId)) {
        ss << "Status: Unlocked";
    } else if (skillTree->CanUnlockSkill(selectedSkillId, *character) == 1) {
        ss << "Status: Available to unlock\n";
        ss << "Press SPACE to unlock";
    } else {
        ss << "Status: Locked";
        
        // Show prerequisites
        const auto& prereqs = node->GetPrerequisites();
        if (!prereqs.empty()) {
            ss << "\n\nRequires:";
            for (const auto& prereq : prereqs) {
                ss << "\n- " << prereq;
                if (skillTree->IsSkillUnlocked(prereq)) {
                    ss << " (✓)";
                } else {
                    ss << " (✗)";
                }
            }
        }
        
        // Show exclusions if relevant
        const auto& excl = node->GetExclusions();
        if (!excl.empty()) {
            ss << "\n\nMutually exclusive with:";
            for (const auto& ex : excl) {
                ss << "\n- " << ex;
                if (skillTree->IsSkillUnlocked(ex)) {
                    ss << " (already unlocked)";
                }
            }
        }
    }
    
    skillInfoText.setString(ss.str());
    
    // Calculate text width for proper wrapping
    const float maxWidth = infoPanel.getSize().x - 40.f;
    const std::string& text = skillInfoText.getString();
    
    // Wrap text for better display
    std::string wrappedText;
    std::istringstream iss(text);
    std::string line;
    float lineWidth = 0.f;
    
    while (std::getline(iss, line)) {
        if (line.empty()) {
            wrappedText += "\n";
            continue;
        }
        
        std::string currentLine;
        std::istringstream wordStream(line);
        std::string word;
        
        while (wordStream >> word) {
            // Calculate width of this word
            sf::Text testText(word + " ", font, skillInfoText.getCharacterSize());
            float wordWidth = testText.getLocalBounds().width;
            
            if (lineWidth + wordWidth > maxWidth) {
                wrappedText += currentLine + "\n";
                currentLine = word + " ";
                lineWidth = wordWidth;
            } else {
                currentLine += word + " ";
                lineWidth += wordWidth;
            }
        }
        
        wrappedText += currentLine + "\n";
        lineWidth = 0.f;
    }
    
    skillInfoText.setString(wrappedText);
}

void SkillTreeGUI::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (!isVisible) return;
    
    // Draw background
    target.draw(background, states);
    
    // Draw connections
    for (const auto& connection : connections) {
        target.draw(connection, states);
    }
    
    // Draw nodes
    for (const auto& [id, nodeGUI] : nodeGUIs) {
        target.draw(nodeGUI, states);
    }
    
    // Draw UI elements
    target.draw(titleText, states);
    target.draw(pointsText, states);
    
    // Draw info panel for the selected skill
    if (!selectedSkillId.empty()) {
        target.draw(infoPanel, states);
        target.draw(skillInfoText, states);
    }
}

void SkillTreeGUI::handleEvent(const sf::Event& event, const sf::Vector2f& mousePos) {
    if (!isVisible) return;
    
    if (event.type == sf::Event::KeyPressed) {
        // Handle keyboard navigation
        navigateSkillTree(event);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        // Handle mouse clicks
        bool foundNode = false;
        
        for (const auto& [id, nodeGUI] : nodeGUIs) {
            if (nodeGUI.contains(mousePos)) {
                selectedSkillId = id;
                foundNode = true;
                updateNodeStates();
                updateSkillInfoText();
                
                // Handle unlocking via mouse click
                if (skillTree->CanUnlockSkill(id, *character) == 1) {
                    skillTree->UnlockSkill(id, *character);
                    updateNodeStates();
                    updatePointsText();
                    updateSkillInfoText();
                }
                
                break;
            }
        }
        
        if (!foundNode) {
            // If clicking outside nodes, keep selection but update UI
            updateNodeStates();
        }
    }
}