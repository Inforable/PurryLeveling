#include "character/Character.hpp"
#include <iostream>

using namespace std;

// Static members definition
int Character::gold = 0;
Inventory* Character::backpack = new Inventory();

Character::Character(): Unit(), exp(0), mastery(0), side(PLAYER) {}

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0), side(PLAYER)
{
    equipped = new Equipment();
}

Character::Character(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped)
    : Unit(name, level), exp(exp), mastery(mastery), skillTree(skillTree), equipped(equipped), side(PLAYER){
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
    target->currentHP -= getEffectiveStats().getSTR();
}

void Character::useSkill(const std::string& skillName, std::vector<Unit*> target, float extraInfo) {
    for (auto it = skillList.begin(); it != skillList.end(); ++it) {
        if ((*it)->getName() == skillName) {
            (*it)->cast(this, target, extraInfo);
            break;
        }
    }
}

void Character::reset() {
    fullHeal();
    fullRestore();
    activeEffects.clear();
}

void Character::levelUp() {
    exp -= level * 400;
    level++;
    float scale = Stats::getScale(level);
    float scale2 = scale * scale;

    baseStats.setSPD(21 + static_cast<int>(25 * scale));
    baseStats.setSTR(105 + static_cast<int>(1400 * scale));
    baseStats.setINT(105 + static_cast<int>(1400 * scale));
    baseStats.setHPM(315 + static_cast<int>(11700 * scale));
    baseStats.setMPM(315 + static_cast<int>(11700 * scale));
    baseStats.setARM(static_cast<int>(40 * scale));
    baseStats.setWRD(static_cast<int>(40 * scale));
    baseStats.setHPR(static_cast<int>(21.0f + static_cast<float>(480 * scale2)));
    baseStats.setMPR(static_cast<int>(14.0f + static_cast<float>(486 * scale2)));
    baseStats.setDGC((2.0f + 8.0f * scale) / 100.0f);  // convert to 0.0–1.0
}

void Character::tryLevelUp() {
    while (exp >= level * 400) {
        levelUp();
        std::cout << name << " leveled up to " << level << "!" << std::endl;
    }
}

void Character::onDamageTaken(Unit* caster, int damage) override {
    equipped->getWeapon()->onDamageTaken(caster, this, damage);
    equipped->getArmorBody()->onDamageTaken(caster, this, damage);
    equipped->getArmorHead()->onDamageTaken(caster, this, damage);
    equipped->getArmorFoot()->onDamageTaken(caster, this, damage);
    equipped->getPendant()->onDamageTaken(caster, this, damage);
    Unit::onDamageTaken(caster, damage);
}

void Character::onEffectTaken(Unit* target, Effect* effect) override {
    equipped->getWeapon()->onEffectTaken(target, effect);
    equipped->getArmorBody()->onEffectTaken(target, effect);
    equipped->getArmorHead()->onEffectTaken(target, effect);
    equipped->getArmorFoot()->onEffectTaken(target, effect);
    equipped->getPendant()->onEffectTaken(target, effect);
    Unit::onEffectTaken(target, effect);
}

void Character::resetTurnCount() {
    on
    Unit::resetTurnCount();
    equipped->getWeapon()->resetTurnCount();
    equipped->getArmorBody()->resetTurnCount();
    equipped->getArmorHead()->resetTurnCount();
    equipped->getArmorFoot()->resetTurnCount();
    equipped->getPendant()->resetTurnCount();
}

void Character::onTurnEnd() override {
    equipped->getWeapon()->onTurnEnd(this);
    equipped->getArmorBody()->onTurnEnd(this);
    equipped->getArmorHead()->onTurnEnd(this);
    equipped->getArmorFoot()->onTurnEnd(this);
    equipped->getPendant()->onTurnEnd(this);
    Unit::onTurnEnd();
}