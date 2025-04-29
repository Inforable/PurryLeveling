#ifndef _ASSASSIN_SKILL_FACTORY_HPP
#define _ASSASSIN_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "effect/lasting/CritChanceEffect.hpp"
#include "memory"

class Assassin;

class AssassinSkillFactory{
  public:
    static std::shared_ptr<Skill> CreatePassive();
    static std::shared_ptr<Skill> CreatePassive1();
    static std::shared_ptr<Skill> CreatePassiveA();
    static std::shared_ptr<Skill> CreatePassiveB();

    static std::shared_ptr<Skill> CreateActive1();
    static std::shared_ptr<Skill> CreateActive11();
    static std::shared_ptr<Skill> CreateActive1A();
    static std::shared_ptr<Skill> CreateActive1B();

    static std::shared_ptr<Skill> CreateActive2();
    static std::shared_ptr<Skill> CreateActive21();
    static std::shared_ptr<Skill> CreateActive2A();
    static std::shared_ptr<Skill> CreateActive2B();

    static std::shared_ptr<Skill> CreateActive3();
    static std::shared_ptr<Skill> CreateActive31();
    static std::shared_ptr<Skill> CreateActive3A();
    static std::shared_ptr<Skill> CreateActive3B();

    static std::shared_ptr<Skill> CreateGodlike();
};

#endif