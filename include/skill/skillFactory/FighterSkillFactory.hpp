#ifndef _FIGHTER_SKILL_FACTORY_HPP
#define _FIGHTER_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "unit/character/Character.hpp"
#include "skill/skillFactory/SkillFactory.hpp"
#include <memory>
#include <stdexcept> 


class Fighter;
class FighterSkillFactory {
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
class SkillFactory<Fighter> {
public:
  static std::shared_ptr<Skill> create(const std::string& id, Character& owner) {
    if (id == "1")    return FighterSkillFactory::CreatePassive();
    if (id == "1.1")  return FighterSkillFactory::CreatePassive1();
    if (id == "1A")   return FighterSkillFactory::CreatePassiveA();
    if (id == "1B")   return FighterSkillFactory::CreatePassiveB();

    if (id == "2")    return FighterSkillFactory::CreateActive1(owner);
    if (id == "2.1")  return FighterSkillFactory::CreateActive11(owner);
    if (id == "2A")   return FighterSkillFactory::CreateActive1A(owner);
    if (id == "2B")   return FighterSkillFactory::CreateActive1B(owner);

    if (id == "3")    return FighterSkillFactory::CreateActive2(owner);
    if (id == "3.1")  return FighterSkillFactory::CreateActive21(owner);
    if (id == "3A")   return FighterSkillFactory::CreateActive2A(owner);
    if (id == "3B")   return FighterSkillFactory::CreateActive2B(owner);

    if (id == "4")    return FighterSkillFactory::CreateActive3(owner);
    if (id == "4.1")  return FighterSkillFactory::CreateActive31(owner);
    if (id == "4A")   return FighterSkillFactory::CreateActive3A(owner);
    if (id == "4B")   return FighterSkillFactory::CreateActive3B(owner);

    if (id == "5")    return FighterSkillFactory::CreateGodlike();

    throw std::invalid_argument("Unknown skill ID for Fighter: " + id);
  }
};

#endif