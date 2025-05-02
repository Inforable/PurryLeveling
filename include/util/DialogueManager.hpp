#ifndef _DIALOGUE_MANAGER_HPP
#define _DIALOGUE_MANAGER_HPP

#include "textbox/Textbox.hpp"
#include <SFML/Graphics.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>
#include <vector>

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
        string partnerName;
        string itemName;
        string itemSlot;

        unordered_map<string, string> replacements = {
            {"{player}", playerName},
            {"{partner}", partnerName},
            {"{itemName}", itemName},
            {"{slot}", itemSlot}
        };

        Font& font;
        Textbox speakerBox;
        Textbox dialogueBox;
        vector<Textbox> choiceBoxes;

        RectangleShape dialogueBackground;
        vector<RectangleShape> choiceBackgrounds;
        
        bool isDialogueActive;
        bool showingChoices;
        int selectedChoiceIndex;

        string processText(const string& target, const unordered_map<string, string>& replacements) const;

        void setupTextboxes();
        void setupChoiceBoxes(const vector<DialogueChoice>& choices);

    public:
        DialogueManager(sf::Font& font);
        
        bool loadDialogueFromFile(const string& filePath);

        void startDialogue(const string& dialogueKey);

        bool hasDialogueKey(const string& dialogueKey) const { return dialogueData.contains(dialogueKey); }

        bool advanceDialogue();
        void selectChoice(int choiceIndex);

        void handleInput(const Event& event);

        void draw(RenderWindow& window);

        void setPlayerName(const string& name);
        void setPartnerName(const string& name);
        void setItemName(const string& name);
        void setItemSlot(const string& slot);
        bool isActive() const { return isDialogueActive; }
        bool hasChoices() const { return showingChoices; }
        void layout(const RenderWindow& win);
        void layoutChoiceBoxes();
        const std::string &getCurrentKey() const { return currentDialogueKey; }

        string getPartnerName() const;

        // Speaker Box Resize
        void resizeSpeaker(int size) { speakerBox.resize(size); }
        // Dialogue Box Resize
        void resizeBox(int size) { dialogueBox.resize(size); }
        // Choice Box Resize
        void resizeChoice(int size) { for(auto it = choiceBoxes.begin(); it != choiceBoxes.end(); ++it) it->resize(size);}
};

#endif