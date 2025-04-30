#ifndef _ASSASSIN_SKILL_FACTORY_HPP
#define _ASSASSIN_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "effect/lasting/CritChanceEffect.hpp"
#include "memory"

class Character;

class AssassinSkillFactory{
  public:
    static std::shared_ptr<Skill> CreatePassive(Character& owner);
    static std::shared_ptr<Skill> CreatePassive1(Character& owner);
    static std::shared_ptr<Skill> CreatePassiveA(Character& owner);
    static std::shared_ptr<Skill> CreatePassiveB(Character& owner);

    static std::shared_ptr<Skill> CreateActive1(Character& owner);
    static std::shared_ptr<Skill> CreateActive11(Character& owner);
    static std::shared_ptr<Skill> CreateActive1A(Character& owner);
    static std::shared_ptr<Skill> CreateActive1B(Character& owner);

    static std::shared_ptr<Skill> CreateActive2(Character& owner);
    static std::shared_ptr<Skill> CreateActive21(Character& owner);
    static std::shared_ptr<Skill> CreateActive2A(Character& owner);
    static std::shared_ptr<Skill> CreateActive2B(Character& owner);

    static std::shared_ptr<Skill> CreateActive3(Character& owner);
    static std::shared_ptr<Skill> CreateActive31(Character& owner);
    static std::shared_ptr<Skill> CreateActive3A(Character& owner);
    static std::shared_ptr<Skill> CreateActive3B(Character& owner);

    static std::shared_ptr<Skill> CreateGodlike(Character& owner);
};

#endif