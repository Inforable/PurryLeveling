#ifndef _BERSERKER_SKILL_FACTORY_HPP
#define _BERSERKER_SKILL_FACTORY_HPP

#include "skill/skill/Skill.hpp"
#include "unit/character/Character.hpp"
#include <memory>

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

#endif