#include "mob/CommonMob.hpp"
#include "gui/Animation.hpp"
#include <iostream>

using namespace std;

CommonMob::CommonMob(string name, int level, int baseExp)
    : Unit(name, level), baseExpReward(baseExp), rageActive(false) {}

CommonMob::~CommonMob() {}

void Mob::attack(Unit *target)
{
    int damage = attackDamage;
    if (rageActive)
        damage = static_cast<int>(damage * 1.5);
    target->takeDamage(damage);
    cout << name << " attacks for " << damage << " damage.\n";
}

void CommonMob::useSkill(Skill *skill, Unit *target)
{
    if (currentMana >= skill->getManaCost())
    {
        currentMana -= skill->getManaCost();
        int totalDamage = skill->getBaseDamage();
        if (rageActive)
            totalDamage = static_cast<int>(totalDamage * 1.5);
        target->takeDamage(totalDamage);
        cout << name << " uses skill " << skill->getName()
             << " dealing " << totalDamage << " damage.\n";

        if ((float)rand() / RAND_MAX <= skill->getEffectChance())
        {
            for (Effect *eff : skill->getEffects())
            {
                target->addEffect(eff);
            }
        }
    }
    else
    {
        cout << name << " tried to use " << skill->getName() << " but lacks mana.\n";
    }
}

void CommonMob::reset()
{
    rageActive = false;
    activeEffects.clear();
}

int CommonMob::getExpReward() const
{
    return baseExpReward;
}

vector<Item *> CommonMob::getLoot() const
{
    return lootTable;
}

void CommonMob::triggerRage()
{
    rageActive = true;
    cout << name << " enters RAGE MODE!\n";
}

bool CommonMob::isRageActive() const
{
    return rageActive;
}
