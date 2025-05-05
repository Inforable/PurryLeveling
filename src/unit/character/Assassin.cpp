#include "unit/character/Assassin.hpp"
#include "skill/skillFactory/AssassinSkillFactory.hpp"
#include "skill/SkillNode.hpp"
#include "skill/SkillTree.hpp"
#include <iostream>
#include "util/RandomHelper.hpp"
Assassin::Assassin(const std::string &name)
    : Character(name)
{
    crit_chance = 0.01f;    // 1%
    crit_multiplier = 1.0f; // 1x
    // initIdleFromSheet(
    //     "assets/images/unit/character/assassin/Assassin-Idle.png",
    //     32, 32, 10, 32, 32, 8.f, 125.f);
    this->skillTree = new SkillTree("Assassin", *this);

}

Assassin::Assassin()
    : Character()
{
    crit_chance = 0.01f;    // 1%
    crit_multiplier = 1.0f; // 1x
    // initIdleFromSheet(
    //     "assets/images/unit/character/assassin/Assassin-Idle.png",
    //     32, 32, 10, 32, 32, 8.f, 125.f);
    this->skillTree = new SkillTree("Assassin", *this);
}

Assassin::Assassin(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Inventory *equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {
        float scale = Stats::getScale(level);
    baseStats.setBonusStats("SPD", static_cast<int>(20.0f * scale * scale));

    if (skillTree == nullptr) {
        this->skillTree = new SkillTree("Assassin", *this);
    }

    crit_chance = (1.0f + 49.0f * scale) / 100.0f;
    crit_multiplier = 1.0f + 3.0f * scale;
    }
    
Assassin::Assassin(std::string name, int level, int exp, int mastery, SkillTree *skillTree) : Character(name, level, exp, mastery, skillTree)
{

    float scale = Stats::getScale(level);
    baseStats.setBonusStats("SPD", static_cast<int>(20.0f * scale * scale));

    crit_chance = (1.0f + 49.0f * scale) / 100.0f;
    crit_multiplier = 1.0f + 3.0f * scale;

    // for (const auto& skill : skillList) {
    //     if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
    //         std::cout << skill->getName() << std::endl;
    //         applyPassiveSkillEffect(skill->getName());
    //         break;
    //     }
    // }

    // initIdleFromSheet(
    //     "assets/images/unit/character/assassin/Assassin-Idle.png",
    //     32, 32, 10, 32, 32, 8.f, 125.f);
}

float Assassin::getCritChance() const
{
    return crit_chance;
}

void Assassin::setCritChance(float chance)
{
    crit_chance = chance;
}

float Assassin::getCritMult() const
{
    return crit_multiplier;
}

void Assassin::setCritMult(float mult)
{
    crit_multiplier = mult;
}

void Assassin::attack(Unit *target)
{
    int baseDamage = getEffectiveStats().getSTR();
    float roll = static_cast<float>(rand()) / RAND_MAX;
    int damage = baseDamage;

    if (roll < crit_chance)
    {
        damage = static_cast<int>(baseDamage * crit_multiplier);
        std::cout << name << " lands a critical hit!" << std::endl;
    }

    std::cout << name << " attacks " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    target->onDamageTaken(this, damage, true);
}

bool Assassin::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    float roll = static_cast<float>(rand()) / RAND_MAX;
    if (roll < crit_chance)
    {
        // useSkill(skillName, target, crit_multiplier);
        std::cout << name << " lands a critical hit!" << std::endl;
        return false;
    }
    return Unit::useSkill(skillName, target);
}

void Assassin::levelUp()
{
    // Hitung bonus SPD lama dari level sebelumnya
    float scaleBefore = Stats::getScale(level);
    int oldBonusSPD = static_cast<int>(20.0f * scaleBefore * scaleBefore);
    baseStats.setBonusStats("SPD", (-1) * oldBonusSPD);

    // Naik level
    Character::levelUp();

    // Hitung bonus SPD baru
    float scaleAfter = Stats::getScale(level);
    int newBonusSPD = static_cast<int>(20.0f * scaleAfter * scaleAfter);
    baseStats.setBonusStats("SPD", newBonusSPD);

    // Update crit stats
    crit_chance = (1.0f + 49.0f * scaleAfter) / 100.0f;
    crit_multiplier = 1.0f + 3.0f * scaleAfter;
    
    for (const auto& skill : skillList) {
        if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
            applyPassiveSkillEffect(skill->getName());
            break;
        }
    }
}

// void Assassin::takeDamage(int amount) {
//     // float dodgeChance = getEffectiveStats().getDGC();
//     // float agilityFactor = getEffectiveStats().getSPD() / 200.0f;
//     // float totalMissChance = dodgeChance + agilityFactor;

//     // float roll = static_cast<float>(rand()) / RAND_MAX;
//     // if (roll < totalMissChance) {
//     //     std::cout << name << " dodged the attack!" << std::endl;
//     //     return;
//     // }

//     std::cout << name << " dodged the attack gracefully like a shadow!" << std::endl;
//     currentHP -= amount;
//     Unit::clampHP();
// }

void Assassin::setSkillTree()
{
    std::cout << name << "'s skill tree is initialized.\n";
    // Future implementation
}

float Assassin::computeMultiplier(std::shared_ptr<Skill> skill)
{
    if (skill->getSkillType() != SkillType::DAMAGE_SKILL)
        return 0;
    if (RandomUtil::takeChance(crit_chance * 100))
    {
        // di sini remove apa buat reset stack?

        return crit_multiplier;
    }
    return 1;
}

void Assassin::applyPassiveSkillEffect(const std::string& name){
    if (name == "Athena's Insight") {
        (AssassinSkillFactory::CreatePassive())->cast(this, {}, 0);
    } else if (name == "Athena's Insight II") {
        (AssassinSkillFactory::CreatePassive1())->cast(this, {}, 0);
    } else if (name == "Athena's Insight III") {
        (AssassinSkillFactory::CreatePassiveA())->cast(this, {}, 0);
    } else if (name == "Athena's Insight IV") {
        (AssassinSkillFactory::CreatePassiveB())->cast(this, {}, 0);
    }
}

std::string Assassin::getClassName() const {
    return "Assassin";
}