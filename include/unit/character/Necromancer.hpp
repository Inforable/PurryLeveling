#ifndef _NECROMANCER_HPP
#define _NECROMANCER_HPP

#include "unit/character/Character.hpp"
#include <vector>

class Necromancer : public Character {
private:
    int summon;          // Jumlah minion aktif
    float summonChance;  // Peluang memanggil minion per attack

public:
    Necromancer(const std::string& name);
    Necromancer();
    Necromancer(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped);

    void attack(Unit* target) override;
    void useSkill(const std::string& skillName, std::vector<Unit*> target) override;
    void levelUp() override;
    void reset() override;
    void setSkillTree() override;
};

#endif