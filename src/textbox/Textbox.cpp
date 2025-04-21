#include "textbox/Textbox.hpp"

Textbox::Textbox() {}

Textbox::Textbox(int size, Color color, bool sel) {
    isSelected = sel;
    textbox.setCharacterSize(size);
    textbox.setFillColor(color);
    if (sel) {
        textbox.setString("_");
    } else {
        textbox.setString("");
    }
}

void Textbox::inputLogic(int charTyped) {
    if(charTyped != DELETE_KEY && charTyped != ENTER_KEY && charTyped != ESCAPE_KEY) {
        text << static_cast<char>(charTyped);
    }else if(charTyped == DELETE_KEY) {
        if(text.str().length() > 0) {
            deleteLastChar();
        }
    }
    textbox.setString(text.str() + "_");
}

void Textbox::deleteLastChar() {
    string t = text.str();
    t.pop_back();
    text.str("");
    text << t;
}

void Textbox::setFont(Font &font) {
    textbox.setFont(font);
}

void Textbox::setPosition(Vector2f pos) {
    textbox.setPosition(pos);
}

void Textbox::setLimit(bool ToF) {
    hasLimit = ToF;
}

void Textbox::setLimit(bool ToF, int lim) {
    hasLimit = ToF;
    limit = lim;
}

void Textbox::setSelected(bool sel) {
    isSelected = sel;
    if(!sel) {
        string t = text.str();
        textbox.setString(t);
    }
}

string Textbox::getText() {
    return text.str();
}

void Textbox::drawTo(RenderWindow &window) {
    window.draw(textbox);
}

void Textbox::typedOn(Event input) {
    if(isSelected) {
        int charTyped = input.text.unicode;
        if(charTyped < 128) {
            if(hasLimit) {
                if(text.str().length() <= limit) {
                    inputLogic(charTyped);
                } else if(text.str().length() > limit && charTyped == DELETE_KEY) {
                    deleteLastChar();
                }
            } else {
                inputLogic(charTyped);
            }
        } 
    }
}