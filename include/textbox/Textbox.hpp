/* Textbox header file */
#ifndef _TEXTBOX_HPP
#define _TEXTBOX_HPP

#include <iostream>
#include <SFML/Graphics.hpp>
#include <sstream>

#define DELETE_KEY 8
#define ENTER_KEY 13
#define ESCAPE_KEY 27
#define SPACE_KEY 32

using namespace std;
using namespace sf;

class Textbox {
    private:
        Text textbox;
        ostringstream text;
        bool isSelected = false;
        bool hasLimit = false;
        int limit;

        void inputLogic(int charTyped);
        void deleteLastChar();
    public:
        Textbox();
        Textbox(int size, Color color, bool sel);

        Textbox(const Textbox&)            = delete;
        Textbox& operator=(const Textbox&) = delete;

        Textbox(Textbox&&)            noexcept = default;
        Textbox& operator=(Textbox&&) noexcept = default;
        
        void setFont(Font &font);
        void setColor(const Color &color);
        void setPosition(Vector2f pos);
        void setLimit(bool ToF);
        void setLimit(bool ToF, int lim);
        void setSelected(bool sel);
        string getText();
        void resize(int nSize) { textbox.setCharacterSize(nSize); }
        void drawTo(RenderWindow &window);
        void typedOn(Event input);
        void clear();
        void setText(const string& str);
        void setWrappedText(const string& str, float maxWidth);
        Vector2f getPosition() const { return textbox.getPosition(); }
};

#endif