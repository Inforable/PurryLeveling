#include "unit/character/Character.hpp"
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"
#include <iostream>
#include <sstream>

using namespace std;

// Static members definition
int Character::gold = 0;

Character::Character() : Unit(), exp(0), mastery(0)
{
    this->tag = Tag::PLAYER;
}

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0)
{
    this->tag = Tag::PLAYER;
}

Character::Character(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* inventory)
    : Unit(name, level), exp(exp), mastery(mastery), backpack(inventory) {//skillTree(skillTree), equipped(equipped){
        this->tag = Tag::PLAYER;
        this->skillList = skillTree->GetAvailableSkills(*this);
    }
    
Character::Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree)
    : Unit(name, level), exp(exp), mastery(mastery), skillTree(skillTree)
{
    this->tag = Tag::PLAYER;
    this->skillList = skillTree->GetAvailableSkills(*this);
}

Character::~Character()
{
    // if (skillTree) {
    //     delete skillTree;
    //     skillTree = nullptr;
    // }
    // if (backpack) {
    //     delete backpack;
    //     backpack = nullptr;
    // }
    // if (equipped) {
    //     delete equipped;
    //     equipped = nullptr;
    // }
}

int Character::getExp() const { return exp; }
int Character::getMastery() const { return mastery; }
SkillTree* Character::getSkillTree() const {return skillTree;}

void Character::addExp(int amount)
{
    exp += amount;
}

void Character::gainMastery(int amount)
{
    mastery += amount;
}

void Character::useMastery(int amount) {
    mastery -= amount;
}

int Character::getGold() {
    return gold;
}

void Character::addGold(int amount)
{
    gold += amount;
}

void Character::spendGold(int amount)
{
    if (gold >= amount)
    {
        gold -= amount;
    }
    else
    {
        cout << "Not enough gold!\n";
    }
}

Inventory *Character::getInventory()
{
    return backpack;
}

void Character::setInventory(Inventory* inv) {
    this->backpack = inv;
}

void Character::attack(Unit *target)
{
    int x = target->onDamageTaken(this, getEffectiveStats().getSTR(), true);
}

void Character::setLevel(int lvl) {
    if (lvl <= 0) {
        lvl = 1;
    }
    level = lvl;
}

void Character::reset()
{
    fullHeal();
    fullRestore();
    for (auto &[name, effect] : activeEffects)
    {
        effect->remove(this);
    }
    activeEffects.clear();
    skillList.clear();
}

void Character::levelUp()
{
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
    baseStats.setDGC((2.0f + 8.0f * scale) / 100.0f); // convert to 0.0–1.0
}

void Character::tryLevelUp()
{
    while (exp >= level * 400)
    {
        levelUp();
        std::cout << name << " leveled up to " << level << "!" << std::endl;
    }
}

bool Character::useSkill(const std::string &skillName, std::vector<Unit *> targets)
{
    return Unit::useSkill(skillName, targets);
}

int Character::onDamageTaken(Unit *caster, int damage, bool isPhysical)
{
    // damage = equipped->getWeapon()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorBody()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorHead()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorFoot()->onDamageTaken(caster, this, damage);
    // damage = equipped->getPendant()->onDamageTaken(caster, this, damage);
    return this->Unit::onDamageTaken(caster, damage, isPhysical);
}

bool Character::onEffectTaken(Unit *target, std::shared_ptr<Effect> effect)
{
    // bool isTaken = equipped->getWeapon()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorBody()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorHead()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorFoot()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getPendant()->onEffectTaken(target, this, effect);
    bool isTaken = Unit::onEffectTaken(target, effect);
    return isTaken;
}

void Character::onTurnEnd()
{
    // equipped->getWeapon()->onTurnEnd(this);
    // equipped->getArmorBody()->onTurnEnd(this);
    // equipped->getArmorHead()->onTurnEnd(this);
    // equipped->getArmorFoot()->onTurnEnd(this);
    // equipped->getPendant()->onTurnEnd(this);
    Unit::onTurnEnd();
}

bool Character::onTurnStart()
{
    // equipped->getWeapon()->onTurnStart(this);
    // equipped->getArmorBody()->onTurnStart(this);
    // equipped->getArmorHead()->onTurnStart(this);
    // equipped->getArmorFoot()->onTurnStart(this);
    // equipped->getPendant()->onTurnStart(this);
    bool takeTurn = Unit::onTurnStart();
    return takeTurn;
}

void Character::saveCharacters(const std::vector<std::unique_ptr<Character>> &characters, const std::string &path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        std::cerr << "Gagal membuka file: " << path << std::endl;
        return;
    }

    for (const auto& ch : characters) {
        out << ch->getName() << " "
            << ch->getMastery() << " "
            << ch->getExp() << " "
            << ch->getLevel() << " "
            << Character::getGold() << " "
            << ch->getClassName() << "\n";
    }

    out.close();
}

void Character::loadCharacters(std::vector<std::unique_ptr<Character>>& characters, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        std::cerr << "Gagal membuka file karakter: " << path << "\n";
        return;
    }

    characters.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string name, role;
        int mastery, exp, level, gold;

        if (!(iss >> name >> mastery >> exp >> level >> gold >> role)) {
            std::cerr << "Format invalid di line: " << line << "\n";
            continue;
        }

        std::unique_ptr<Character> c;
        if (role == "Fighter")       {c = std::make_unique<Fighter>(name); c->initIdleFromSheet("assets/images/unit/character/fighter/Soldier-Idle.png", 100, 100, 6, 24, 24, 6.f, 24.f);}
        else if (role == "Assassin") {c = std::make_unique<Assassin>(name); c->initIdleFromSheet("assets/images/unit/character/assassin/2assin_idle.png", 64, 64, 3, 64, 64, 8.f, 32.f);}
        else if (role == "Mage")     {c = std::make_unique<Mage>(name); c->initIdleFromSheet("assets/images/unit/character/mage/Mage-Idle.png", 21, 21, 4, 21, 21, 6.f, 24.f);}
        else if (role == "Berserker"){c = std::make_unique<Berserker>(name); c->initIdleFromSheet("assets/images/unit/character/berserker/berserker_idle.png", 102, 102, 5, 102, 102, 6.f, 32.f);}
        else if (role == "Necromancer") {c = std::make_unique<Necromancer>(name); c->initIdleFromSheet("assets/images/unit/character/necromancer/owomancer_idle.png", 64, 64, 5, 64, 64, 6.f, 32.f);}
        else {
            std::cerr << "Role tidak dikenal: " << role << "\n";
            continue;
        }

        if (level <= 0) {
            level = 1;
        }
        c->setLevel(level);

        c->addExp(exp);
        c->gainMastery(mastery);
        Character::addGold(gold);
        c->setSkillTree();
        characters.push_back(std::move(c));
    }

    in.close();
}