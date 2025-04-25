#ifndef _SKILLCASTER_MOB_HPP
#define _SKILLCASTER_MOB_HPP

#include "mob/Mob.hpp"
#include "skill/Skill.hpp"
#include <vector>
#include <string>

#define CREEP_MAX_SKILLS 2

class SkillCasterMob : public Mob {
protected:
    std::vector<Skill*> skills; // hanya 1–2 skill aktif

public:
    SkillCasterMob(std::string name, int level, int baseExp);
    virtual ~SkillCasterMob();

    void addSkill(Skill* skill);
    Skill* getSkill(int index) const;
    int getSkillCount() const;

    virtual void castSkill(int index, Unit* target);

    virtual void attack(Unit* target) = 0;
    virtual void reset() override;
};

#endif