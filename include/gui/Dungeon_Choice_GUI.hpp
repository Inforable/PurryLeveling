// include/gui/Dungeon_Choice_GUI.hpp
#pragma once

#include <SFML/Graphics.hpp>
#include "inventory/Inventory.hpp"
#include "util/QuestManager.hpp"
#include "unit/character/Character.hpp"
#include "mob/MobLootManager.hpp"

// Show a menu to pick one of the 3 dungeon themes (Ruins, Forests, Tundra)
// or go Back to the main menu.  Calls runRuins / runForests / runTundra.
void runDungeonChoice(sf::RenderWindow &window, Inventory &inv, MobLootManager &glbMl, int &qID, QuestManager &qm, std::vector<Unit *> &party_, sf::Font& font);
