#ifndef _ASSASSIN_SKILL_FACTORY_HPP
#define _ASSASSIN_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "effect/lasting/CritChanceEffect.hpp"
#include "memory"

class Assassin;

class AssassinSkillFactory{
  public:
    static Skill* CreatePassive();
    static Skill* CreatePassive1();
    static Skill* CreatePassiveA();
    static Skill* CreatePassiveB();

    static Skill* CreateActive1();
    static Skill* CreateActive11();
    static Skill* CreateActive1A();
    static Skill* CreateActive1B();

    static Skill* CreateActive2();
    static Skill* CreateActive21();
    static Skill* CreateActive2A();
    static Skill* CreateActive2B();

    static Skill* CreateActive3();
    static Skill* CreateActive31();
    static Skill* CreateActive3A();
    static Skill* CreateActive3B();

    static Skill* CreateGodlike();
};

#endif