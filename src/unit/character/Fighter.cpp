#include "unit/character/Fighter.hpp"
#include <iostream>
#include <cstdlib> // for rand()

#include "effect/lasting/BlockBoostEffect.hpp"

#include "effect/lasting/BlockBoostEffect.hpp"

Fighter::Fighter(const std::string& name)
    : Character(name) {
    blockChance = 0.1f; // 10% block by default
    blockChance = 0.1f; // 10% block by default

    this->skillTree = new SkillTree("Fighter", *this);
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Fighter::Fighter() : Character()
{
    blockChance = 0.1f;
    this->skillTree = new SkillTree("Fighter", *this);
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Fighter::Fighter(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) 
    {

        float scale = Stats::getScale(level);
        for (const auto& skill : skillList) {
            if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
                applyPassiveSkillEffect(skill->getName());
            }
        }
    
        // blockChance = 0.1f + 0.2f * pow(scale, 1.2f);
        baseStats.setBonusStats("STR", static_cast<int>(45.0f * pow(scale, 1.4f)));

        if (skillTree == nullptr) {
            this->skillTree = new SkillTree("Fighter", *this);
        }
    
        // initIdleFromSheet(
        //     "assets/images/unit/character/fighter/Soldier-Idle.png",
        //     100, 100, 6, 24, 24, 6.f, 125.f);
    }
    
Fighter::Fighter(std::string name, int level, int exp, int mastery, SkillTree *skillTree) : Character(name, level, exp, mastery, skillTree)
{

    float scale = Stats::getScale(level);
    for (const auto& skill : skillList) {
        if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
            applyPassiveSkillEffect(skill->getName());
        }
    }

    // blockChance = 0.1f + 0.2f * pow(scale, 1.2f);
    baseStats.setBonusStats("STR", static_cast<int>(45.0f * pow(scale, 1.4f)));

    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}
void Fighter::applyPassiveSkillEffect(const std::string& name) {
    if (name == "Signature") {
        blockChance += 0.10f;
    } else if (name == "Signature II") {
        blockChance += 0.15f;
    } else if (name == "Signature III") {
        blockChance += 0.20f;
    } else if (name == "Signature IV") {
        blockStack = 0; // Initialize custom stack mechanic
        passiveIVActive = true;
    }
}

void Fighter::attack(Unit *target)
{
    int damage = getEffectiveStats().getSTR();
    std::cout << name << " punches " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    target->onDamageTaken(this, damage, true);
}

// void Fighter::takeDamage(int amount) {
//     float roll = static_cast<float>(rand()) / RAND_MAX;
//     if (roll < blockChance) {
//         std::cout << name << " blocked the attack!" << std::endl;
//         return;
//     }

//     std::cout << name << " was hit for " << amount << " damage!" << std::endl;
//     currentHP -= amount;
//     clampHP();
// }

bool Fighter::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    if (!Unit::useSkill(skillName, target)) return false;
    int str = getEffectiveStats().getSTR();
    heal(static_cast<int>(str * 0.25f));
    clampHP();
    return true;
    // std::cout << name << " recovers " << healAmount << " HP from inner strength!" << std::endl;
}

void Fighter::levelUp()
{
    // Hitung bonus STR lama dari level sebelumnya
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusSTR = static_cast<int>(45.0f * pow(scaleBefore, 1.4f));
    baseStats.setBonusStats("STR", (-1) * oldBonusSTR);

    // Naik level
    Character::levelUp();

    // Hitung bonus STR baru
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusSTR = static_cast<int>(45.0f * pow(scaleAfter, 1.4f));
    baseStats.setSTR(baseStats.getSTR() + newBonusSTR);
}

void Fighter::setSkillTree()
{
    std::cout << name << "'s Fighter skill tree is initialized." << std::endl;
    // Future implementation
}

bool Fighter::onTurnStart() {
    if (passiveIVActive) {
        blockStack += 1;
        blockChance = std::min(0.06f * blockStack, 1.0f); // +6% per stack
        std::cout << name << " gains block stack (" << blockStack << ") → " << (blockChance * 100) << "% block\n";
    }

    return Character::onTurnStart();
}

int Fighter::onDamageTaken(Unit* caster, int damage, bool isPhysical){
    if (static_cast<float>(rand()) / RAND_MAX <= getTotalBlockChance()) {
        std::cout << name << " blocks the attack!\n";
        if (passiveIVActive) {
            blockStack = 0;
            blockChance = 0;
        }
        return Character::onDamageTaken(caster, damage * 0.5f, isPhysical); // block = reduce 50%
    }
    return Character::onDamageTaken(caster, damage, isPhysical);
}
float Fighter::computeMultiplier(std::shared_ptr<Skill> skill) {
    if (skill->getSkillType() != SkillType::DAMAGE_SKILL) return 0.0f;

    std::string name = skill->getName();
    float baseMult = 1.0f;

    if (name == "Strike") baseMult = 2.0f;
    else if (name == "Strike II") baseMult = 2.5f;
    else if (name == "Imbalancing Strike") baseMult = 1.5f;
    else if (name == "Exhausting Strike") {
        int currentMP = getCurrentMana();
        setCurrentMP(0); // MP drain logic
        return static_cast<float>(currentMP) / getEffectiveStats().getSTR(); // custom scaling
    }
    else if (name == "Perseverance") {
        float missingRatio = 1.0f - (float)getCurrentMana() / getMaxMana();
        baseMult = 0.04f * (missingRatio * 10.0f); // 10% → 1.0 step
        return baseMult;
    }

    // Apply possible status effects (e.g., StrengthenEffect)
    for (auto& [key, eff] : activeEffects) {
        baseMult = eff->modifyOutgoingMultiplier(this, baseMult);
    }

    return baseMult;
}

float Fighter::getTotalBlockChance() const {
    float total = blockChance;
    for (const auto& [key, eff] : activeEffects) {
        if (auto boost = std::dynamic_pointer_cast<BlockBoostEffect>(eff)) {
            total += boost->getBonusChance();
        }
    }
    return std::min(total, 1.0f); // Clamp ke 100%
}

std::string Fighter::getClassName() const {
    return "Fighter";
}