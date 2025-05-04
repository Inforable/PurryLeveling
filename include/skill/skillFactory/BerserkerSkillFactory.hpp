#ifndef _BERSERKER_SKILL_FACTORY_HPP
#define _BERSERKER_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "unit/character/Character.hpp"
#include "skill/skillFactory/SkillFactory.hpp"
#include <memory>
#include <stdexcept> 


class Berserker;
class BerserkerSkillFactory {
public:
  // Passive skills (do not require owner context)
  static std::shared_ptr<Skill> CreatePassive();
  static std::shared_ptr<Skill> CreatePassive1();
  static std::shared_ptr<Skill> CreatePassiveA();
  static std::shared_ptr<Skill> CreatePassiveB();

  // Active skills (require Character reference for scaling)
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
class SkillFactory<Berserker> {
public:
  static std::shared_ptr<Skill> create(const std::string& id, Character& owner) {
    if (id == "1")    return BerserkerSkillFactory::CreatePassive();
    if (id == "1.1")  return BerserkerSkillFactory::CreatePassive1();
    if (id == "1A")   return BerserkerSkillFactory::CreatePassiveA();
    if (id == "1B")   return BerserkerSkillFactory::CreatePassiveB();

    if (id == "2")    return BerserkerSkillFactory::CreateActive1(owner);
    if (id == "2.1")  return BerserkerSkillFactory::CreateActive11(owner);
    if (id == "2A")   return BerserkerSkillFactory::CreateActive1A(owner);
    if (id == "2B")   return BerserkerSkillFactory::CreateActive1B(owner);

    if (id == "3")    return BerserkerSkillFactory::CreateActive2(owner);
    if (id == "3.1")  return BerserkerSkillFactory::CreateActive21(owner);
    if (id == "3A")   return BerserkerSkillFactory::CreateActive2A(owner);
    if (id == "3B")   return BerserkerSkillFactory::CreateActive2B(owner);

    if (id == "4")    return BerserkerSkillFactory::CreateActive3(owner);
    if (id == "4.1")  return BerserkerSkillFactory::CreateActive31(owner);
    if (id == "4A")   return BerserkerSkillFactory::CreateActive3A(owner);
    if (id == "4B")   return BerserkerSkillFactory::CreateActive3B(owner);

    if (id == "5")    return BerserkerSkillFactory::CreateGodlike();

    throw std::invalid_argument("Unknown skill ID for Berserker: " + id);
  }
};

#endif