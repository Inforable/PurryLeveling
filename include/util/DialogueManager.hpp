#ifndef _DIALOGUE_MANAGER_HPP
#define _DIALOGUE_MANAGER_HPP

#include "textbox/Textbox.hpp"
#include <SFML/Graphics.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <map>
#include <memory>

using json = nlohmann::json;
using namespace std;
using namespace sf;

struct DialogueExpression {
    string character;
    string pose;
};

struct DialogueLine {
    string speaker;
    string line;
    DialogueExpression expression;
};

struct DialogueChoice {
    string text;
    string next;
};


class DialogueManager {
    private:
        json dialogueData;
        string currentDialogueKey;
        vector<json> currentSection;
        size_t currentLineIndex;
        string playerName;

        Font font;
        Textbox speakerBox;
        Textbox dialogueBox;
        vector<Textbox> choiceBoxes;

        RectangleShape dialogueBackground;
        vector<RectangleShape> choiceBackgrounds;
        
        bool isDialogueActive;
        bool showingChoices;
        int selectedChoiceIndex;

        string processText(const string& text) const;

        void setupTextboxes();
        void setupChoiceBoxes(const vector<DialogueChoice>& choices);

    public:
        DialogueManager();
        
        bool loadDialogueFromFile(const string& filePath);

        void startDialogue(const string& dialogueKey);

        bool advanceDialogue();
        void selectChoice(int choiceIndex);

        void handleInput(const Event& event);

        void draw(RenderWindow& window);

        void setPlayerName(const string& name);
        bool isActive() const { return isDialogueActive; }
        bool hasChoices() const { return showingChoices; }
        void layout(const RenderWindow& win);
        void layoutChoiceBoxes();
        const std::string &getCurrentKey() const { return currentDialogueKey; }
};

#endif