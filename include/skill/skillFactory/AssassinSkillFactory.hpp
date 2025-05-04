#ifndef _ASSASSIN_SKILL_FACTORY_HPP
#define _ASSASSIN_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "effect/lasting/CritChanceEffect.hpp"
#include "skill/skillFactory/SkillFactory.hpp"
#include <memory>
#include <exception>
#include <stdexcept> 

class Character;
class Assassin;

class AssassinSkillFactory {
  public:
    static std::shared_ptr<Skill> CreatePassive();
    static std::shared_ptr<Skill> CreatePassive1();
    static std::shared_ptr<Skill> CreatePassiveA();
    static std::shared_ptr<Skill> CreatePassiveB();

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

    static std::shared_ptr<Skill> CreateGodlike();
};

template <>
class SkillFactory<Assassin> {
public:
  static std::shared_ptr<Skill> create(const std::string& id, Character& owner) {
    if (id == "1")    return AssassinSkillFactory::CreatePassive();
    if (id == "1.1")  return AssassinSkillFactory::CreatePassive1();
    if (id == "1A")   return AssassinSkillFactory::CreatePassiveA();
    if (id == "1B")   return AssassinSkillFactory::CreatePassiveB();

    if (id == "2")    return AssassinSkillFactory::CreateActive1(owner);
    if (id == "2.1")  return AssassinSkillFactory::CreateActive11(owner);
    if (id == "2A")   return AssassinSkillFactory::CreateActive1A(owner);
    if (id == "2B")   return AssassinSkillFactory::CreateActive1B(owner);

    if (id == "3")    return AssassinSkillFactory::CreateActive2(owner);
    if (id == "3.1")  return AssassinSkillFactory::CreateActive21(owner);
    if (id == "3A")   return AssassinSkillFactory::CreateActive2A(owner);
    if (id == "3B")   return AssassinSkillFactory::CreateActive2B(owner);

    if (id == "4")    return AssassinSkillFactory::CreateActive3(owner);
    if (id == "4.1")  return AssassinSkillFactory::CreateActive31(owner);
    if (id == "4A")   return AssassinSkillFactory::CreateActive3A(owner);
    if (id == "4B")   return AssassinSkillFactory::CreateActive3B(owner);

    if (id == "5")    return AssassinSkillFactory::CreateGodlike();

    throw std::invalid_argument("Unknown skill ID for Assassin: " + id);
  }
};

#endif