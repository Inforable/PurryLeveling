#include "unit/character/Character.hpp"
#include <iostream>

using namespace std;

// Static members definition
int Character::gold = 0;

Character::Character(): Unit(), exp(0), mastery(0) {
    equipped = new Equipment();
    this->tag = Tag::PLAYER;
}

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0)
{
    equipped = new Equipment();
    this->tag = Tag::PLAYER;
}

Character::Character(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped)
    : Unit(name, level), exp(exp), mastery(mastery), skillTree(skillTree), equipped(equipped){
        this->tag = Tag::PLAYER;
}

Character::~Character() {
    // if (skillTree) {
    //     delete skillTree;
    //     skillTree = nullptr;
    // }
    // if (backpack) {
    //     delete backpack;
    //     backpack = nullptr;
    // }
    if (equipped) {
        delete equipped;
        equipped = nullptr;
    }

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

Inventory* Character::getInventory() {
    return backpack;
}

Equipment* Character::getEquipment() const {
    return equipped;
}

void Character::attack(Unit* target) {
    int x = target->onDamageTaken(this, getEffectiveStats().getSTR());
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
    while (!activeEffects.empty()) {
    activeEffects.pop();
    }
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

int Character::onDamageTaken(Unit* caster, int damage) {
    // damage = equipped->getWeapon()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorBody()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorHead()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorFoot()->onDamageTaken(caster, this, damage);
    // damage = equipped->getPendant()->onDamageTaken(caster, this, damage);
    return this->Unit::onDamageTaken(caster, damage);
}

bool Character::onEffectTaken(Unit* target, Effect* effect) {
    bool isTaken = equipped->getWeapon()->onEffectTaken(target, this, effect);
    isTaken = equipped->getArmorBody()->onEffectTaken(target, this, effect);
    isTaken = equipped->getArmorHead()->onEffectTaken(target, this, effect);
    isTaken = equipped->getArmorFoot()->onEffectTaken(target, this, effect);
    isTaken = equipped->getPendant()->onEffectTaken(target, this, effect);
    isTaken = Unit::onEffectTaken(target, effect);
    return isTaken;
}

void Character::onTurnEnd() {
    // equipped->getWeapon()->onTurnEnd(this);
    // equipped->getArmorBody()->onTurnEnd(this);
    // equipped->getArmorHead()->onTurnEnd(this);
    // equipped->getArmorFoot()->onTurnEnd(this);
    // equipped->getPendant()->onTurnEnd(this);
    Unit::onTurnEnd();
}

void Character::onTurnStart() {
    // equipped->getWeapon()->onTurnStart(this);
    // equipped->getArmorBody()->onTurnStart(this);
    // equipped->getArmorHead()->onTurnStart(this);
    // equipped->getArmorFoot()->onTurnStart(this);
    // equipped->getPendant()->onTurnStart(this);
    Unit::onTurnStart();

    // KONTROL KARAKTER
    // CLIControl();
}