#include "util/DialogueManager.hpp"
#include <fstream>
#include <iostream>

DialogueManager::DialogueManager(sf::Font& font)
    :   currentLineIndex(0),
        isDialogueActive(false),
        showingChoices(false),
        selectedChoiceIndex(0),
        playerName("Ash"), partnerName("Matoi"), itemName("Item"), itemSlot("Slot"),
        font(font) {
        
        setupTextboxes();
}

void DialogueManager::setupTextboxes() {
    speakerBox = Textbox(22, Color::Yellow, false);
    speakerBox.setFont(font);
    //speakerBox.setPosition({100.f, 470.f});

    dialogueBox = Textbox(20, Color::White, false);
    dialogueBox.setFont(font);
    //dialogueBox.setPosition({100.f, 510.f});

    //dialogueBackground.setSize({800.f, 200.f});
    dialogueBackground.setFillColor(Color(0, 0, 0, 200));
    //dialogueBackground.setPosition({50.f, 450.f});
}

void DialogueManager::setupChoiceBoxes(const vector<DialogueChoice>& choices) {
    choiceBoxes.clear();
    choiceBackgrounds.clear();

    float panelW    = 400.f;
    float padX      = 20.f;
    float choiceH   = 48.f;
    float wrapWidth = panelW - 2 * padX; 

    for (auto it = choices.begin(); it != choices.end(); ++it) {
        Textbox box(18, Color::White, false);
        box.setFont(font);
        box.setWrappedText(it->text, wrapWidth);
        choiceBoxes.emplace_back(move(box));

        RectangleShape bg;
        bg.setSize({panelW, choiceH});
        bg.setFillColor(Color(40, 40, 40, 200));
        choiceBackgrounds.emplace_back(bg);
    }

    layoutChoiceBoxes();
}

bool DialogueManager::loadDialogueFromFile(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error opening dialogue file: " << filePath << endl;
        return false;
    }

    try {
        file >> dialogueData;
        return true;
    } catch (const json::parse_error& e) {
        cerr << "Error parsing JSON: " << e.what() << endl;
        return false;
    }
}

string DialogueManager::processText(const string& text, const unordered_map<string, string>& replacements) const {
    string result = text;
    for (const auto& [placeholder, replacement] : replacements) {

        string rep = replacement;
        //cout << "replacement: " << replacement << endl;
        //cout << "placeholder: " << placeholder << endl;
        if (placeholder == "{itemName}" || placeholder == "{slot}") {
            size_t pos = rep.find('_');
            while (pos != string::npos) {
                rep.replace(pos, 1, " ");
                pos = rep.find('_', pos + 1);
            }
        }
        size_t start = result.find(placeholder);
        while (start != string::npos) {
            result.replace(start, placeholder.length(), rep);
            start = result.find(placeholder, start + rep.length());
        }
    }
    //cout << "result: " << result << endl;
    return result;
}


void DialogueManager::startDialogue(const string& dialogueKey) {
    if (!dialogueData.contains(dialogueKey)) {
        cerr << "Dialogue key not found: " << dialogueKey << endl;
        return;
    }

    currentDialogueKey = dialogueKey;
    currentSection = dialogueData[dialogueKey].get<vector<json>>();
    currentLineIndex = 0;
    isDialogueActive = true;
    showingChoices = false;

    cout << "Dialogues in " << dialogueKey << ": " << currentSection.size() << endl;

    advanceDialogue();
}

bool DialogueManager::advanceDialogue() {
    if (!isDialogueActive || currentLineIndex >= currentSection.size()) {
        isDialogueActive = false;
        return false;
    }

    cout << "Current Line: " << currentLineIndex << endl;

    const json& currentEntry = currentSection[currentLineIndex];

    float padX      = 20.f;
    float panelW    = dialogueBackground.getSize().x;
    float wrapWidth = panelW - padX*2;

    if (currentEntry.contains("type")) {
        const string& type = currentEntry["type"];

        if (type == "choice") {
            vector<DialogueChoice> choices;
            for (const auto& choice : currentEntry["choices"]) {
                DialogueChoice c;
                c.text = processText(choice["text"], replacements);
                c.next = choice.value("next", "");
                choices.push_back(c);
            }

            setupChoiceBoxes(choices);
            showingChoices = true;
            selectedChoiceIndex = 0;

            if (!choiceBackgrounds.empty()) {
                choiceBackgrounds[0].setFillColor(Color(80, 80, 180, 200));
            }

            layoutChoiceBoxes();

            ++currentLineIndex;
            return true;
        }
        else if (type == "goto" && currentEntry.contains("next")) {
            const string& nextKey = currentEntry["next"];
            startDialogue(nextKey);
            return true;
        }
    }
    else if (currentEntry.contains("speaker") && currentEntry.contains("line")) {
        string speaker = processText(currentEntry["speaker"], replacements);
        string line = processText(currentEntry["line"], replacements);

        speakerBox.setWrappedText(speaker, wrapWidth);

        dialogueBox.setWrappedText(line, wrapWidth);

        ++currentLineIndex;
        return true;
    }

    ++currentLineIndex;

    return advanceDialogue();
}

void DialogueManager::selectChoice(int choiceIndex) {
    if (!showingChoices || choiceBoxes.empty()) {
        return;
    }

    if (selectedChoiceIndex >= 0 && selectedChoiceIndex < choiceBackgrounds.size()) {
        choiceBackgrounds[selectedChoiceIndex].setFillColor(Color(40, 40, 40, 200));
    }

    selectedChoiceIndex = choiceIndex;
    if (selectedChoiceIndex < 0) selectedChoiceIndex = choiceBoxes.size() - 1;
    if (selectedChoiceIndex >= choiceBoxes.size()) selectedChoiceIndex = 0;

    choiceBackgrounds[selectedChoiceIndex].setFillColor(Color(80, 80, 180, 200));
}

void DialogueManager::handleInput(const Event& event) {
    if (!isDialogueActive) {
        return;
    }

    if (event.type == Event::KeyPressed) {
        if (showingChoices) {
            if (event.key.code == Keyboard::Up) {
                selectChoice(selectedChoiceIndex + 1);
            }
            else if (event.key.code == Keyboard::Down) {
                selectChoice(selectedChoiceIndex - 1);
            }
            else if (event.key.code == Keyboard::Enter) {
                showingChoices = false;

                const json& choicesEntry = currentSection[currentLineIndex - 1];
                const json& selectedOption = choicesEntry["choices"][selectedChoiceIndex];
                
                if (selectedOption.contains("next") && !selectedOption["next"].empty()) {
                    startDialogue(selectedOption["next"]);
                }
                else {
                    advanceDialogue();
                }
            }
        }
        else {
            if (event.key.code == Keyboard::Enter || event.key.code == Keyboard::Space) {
                advanceDialogue();
            }
        }

        if (event.key.code == Keyboard::Escape) {
            isDialogueActive = false;
        }
    }
}

void DialogueManager::draw(RenderWindow& window) {
    if (!isDialogueActive) {
        return;
    }

    View old = window.getView();
    window.setView(window.getDefaultView());

    window.draw(dialogueBackground);
    speakerBox.drawTo(window);
    dialogueBox.drawTo(window);

    if (showingChoices) {
        for (size_t i = 0; i < choiceBackgrounds.size(); ++i) {
            window.draw(choiceBackgrounds[i]);
            choiceBoxes[i].drawTo(window);
        }
    }
    window.setView(old);
}

void DialogueManager::setPlayerName(const string& name) { playerName = name; replacements["{player}"] = playerName; }

void DialogueManager::setPartnerName(const string& name) { partnerName = name; replacements["{partner}"] = partnerName; }

void DialogueManager::setItemName(const string& name) { itemName = name; replacements["{itemName}"] = itemName; }

void DialogueManager::setItemSlot(const string& name) { itemSlot = name; replacements["{slot}"] = itemSlot; }

string DialogueManager::getPartnerName() const { return partnerName; }

void DialogueManager::layout(const RenderWindow& win) {
    Vector2f size = win.getDefaultView().getSize();

    const float marginX = 0.125 * size.x;
    const float margin = 40.f;
    const float padX   = 20.f;
    const float padY   = 12.f;
    const float panelH = 0.15 * size.y;
    const float panelW = size.x - 2 * marginX;

    dialogueBackground.setSize({panelW, panelH});
    dialogueBackground.setPosition({marginX, size.y - panelH - margin});

    speakerBox.setPosition({dialogueBackground.getPosition().x + padX,
                            dialogueBackground.getPosition().y + padY});

    dialogueBox.setPosition({speakerBox.getPosition().x,
                             speakerBox.getPosition().y + 32.f});
}

void DialogueManager::layoutChoiceBoxes() {
    const float padX = 20.f;
    // Get the position of the dialogue box
    float yChoices = dialogueBackground.getPosition().y - 60.f;  // Adjust this padding
    float xChoices = dialogueBackground.getPosition().x + dialogueBackground.getSize().x - 400.f; // Right-aligned

    // Set position for each choice box
    for (size_t i = 0; i < choiceBoxes.size(); ++i) {
        choiceBoxes[i].setPosition({xChoices + padX, yChoices});
        choiceBackgrounds[i].setPosition({xChoices, yChoices - 4.f});
        yChoices -= 50.f; // Increase vertical spacing between choices
    }
}