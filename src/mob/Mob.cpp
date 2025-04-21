#include "mob/Mob.hpp"
#include "gui/Animation.hpp"
#include <iostream>

using namespace std;

Mob::Mob(string name, int level, int baseExp)
    : Unit(name, level), baseExpReward(baseExp), rageActive(false) {}

Mob::~Mob() {}

void Mob::attack(Unit *target)
{
    int damage = attackDamage;
    if (rageActive)
        damage = static_cast<int>(damage * 1.5);
    target->takeDamage(damage);
    cout << name << " attacks for " << damage << " damage.\n";
}

void Mob::useSkill(Skill *skill, Unit *target)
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

void Mob::reset()
{
    rageActive = false;
    activeEffects.clear();
}

int Mob::getExpReward() const
{
    return baseExpReward;
}

vector<Item *> Mob::getLoot() const
{
    return lootTable;
}

void Mob::triggerRage()
{
    rageActive = true;
    cout << name << " enters RAGE MODE!\n";
}

bool Mob::isRageActive() const
{
    return rageActive;
}

void Mob::initIdle(const std::string &folder,
                   const std::string &base,
                   int count,
                   float fps,
                   float displaySize)
{
    idleAnim.fps = fps;
    idleAnim.loadFromFiles(folder, base, count);
    float h = idleAnim.frames[0].getSize().y;
    idleAnim.setScale(displaySize / h);
}