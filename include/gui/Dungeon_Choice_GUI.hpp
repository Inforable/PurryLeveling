#pragma once

#include <SFML/Graphics.hpp>
#include "inventory/Inventory.hpp"
#include "util/QuestManager.hpp"
#include "unit/character/Character.hpp"
#include <string>

// Returns the price for a given dungeon rank
int getDungeonPrice(const std::string &rank);

static std::string runRankChoice(sf::RenderWindow &window, Inventory &inv, sf::Font &font, std::vector<Unit *> &party_);

// Show a menu to pick one of the dungeon themes (Ruins, Forests, Tundra)
// or go Back to the main menu.  Calls runRuins / runForests / runTundra.
void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, int &qID, QuestManager &qm, std::vector<Unit *> &party_, sf::Font &font);