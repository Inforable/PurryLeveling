#ifndef _MAGE_SKILL_FACTORY_HPP
#define _MAGE_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "unit/character/Character.hpp"
#include "skill/skillFactory/SkillFactory.hpp"
#include <memory>

class Mage;

class MageSkillFactory{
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
class SkillFactory<Mage> {
public:
  static std::shared_ptr<Skill> create(const std::string& id, Character& owner) {
    if (id == "1")    return MageSkillFactory::CreatePassive();
    if (id == "1.1")  return MageSkillFactory::CreatePassive1();
    if (id == "1A")   return MageSkillFactory::CreatePassiveA();
    if (id == "1B")   return MageSkillFactory::CreatePassiveB();

    if (id == "2")    return MageSkillFactory::CreateActive1(owner);
    if (id == "2.1")  return MageSkillFactory::CreateActive11(owner);
    if (id == "2A")   return MageSkillFactory::CreateActive1A(owner);
    if (id == "2B")   return MageSkillFactory::CreateActive1B(owner);

    if (id == "3")    return MageSkillFactory::CreateActive2(owner);
    if (id == "3.1")  return MageSkillFactory::CreateActive21(owner);
    if (id == "3A")   return MageSkillFactory::CreateActive2A(owner);
    if (id == "3B")   return MageSkillFactory::CreateActive2B(owner);

    if (id == "4")    return MageSkillFactory::CreateActive3(owner);
    if (id == "4.1")  return MageSkillFactory::CreateActive31(owner);
    if (id == "4A")   return MageSkillFactory::CreateActive3A(owner);
    if (id == "4B")   return MageSkillFactory::CreateActive3B(owner);

    if (id == "5")    return MageSkillFactory::CreateGodlike();

    throw std::invalid_argument("Unknown skill ID for Mage: " + id);
  }
};

#endif