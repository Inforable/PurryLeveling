#include "character/Character.hpp"
#include <iostream>

using namespace std;

// Static members definition
int Character::gold = 0;
Inventory* Character::backpack = new Inventory();

Character::Character(): Unit(), exp(0), mastery(0) {}

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0)
{
    equipped = new Equipment();
}

Character::~Character()
{
    delete equipped;
}

int Character::getExp() const { return exp; }
int Character::getMastery() const { return mastery; }

void Character::addExp(int amount) {
    exp += amount;
}

void Character::gainMastery(int amount) {
    mastery += amount;
}

int Character::getGold() {
    return gold;
}

void Character::addGold(int amount) {
    gold += amount;
}

void Character::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
    } else {
        cout << "Not enough gold!\n";
    }
}

Inventory* Character::getInventory() const {
    return backpack;
}

Equipment* Character::getEquipment() const {
    return equipped;
}

void Character::attack(Unit* target) {
    // Basic attack logic placeholder
    target->currentHP -= attackDamage;
}

void Character::useSkill(Unit* target) {
    // Skill logic placeholder
    cout << target->getName();
}

void Character::reset() {
    fullHeal();
    fullRestore();
    activeEffects.clear();
}