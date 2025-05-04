// #ifndef _NECROMANCER_SKILL_FACTORY_HPP
// #define _NECROMANCER_SKILL_FACTORY_HPP

// #include "skill/skill/Skill.hpp"
// #include "unit/character/Character.hpp"
// #include "skill/skillFactory/SkillFactory.hpp"
// #include <memory>
// #include <stdexcept> 


// class Necromancer;

// class NecromancerSkillFactory{
//   public:
//     static std::shared_ptr<Skill> CreatePassive();
//     static std::shared_ptr<Skill> CreatePassive1();
//     static std::shared_ptr<Skill> CreatePassiveA();
//     static std::shared_ptr<Skill> CreatePassiveB();

//     static std::shared_ptr<Skill> CreateActive1(Character& owner);
//     static std::shared_ptr<Skill> CreateActive11(Character& owner);
//     static std::shared_ptr<Skill> CreateActive1A(Character& owner);
//     static std::shared_ptr<Skill> CreateActive1B(Character& owner);

//     static std::shared_ptr<Skill> CreateActive2(Character& owner);
//     static std::shared_ptr<Skill> CreateActive21(Character& owner);
//     static std::shared_ptr<Skill> CreateActive2A(Character& owner);
//     static std::shared_ptr<Skill> CreateActive2B(Character& owner);

//     static std::shared_ptr<Skill> CreateActive3(Character& owner);
//     static std::shared_ptr<Skill> CreateActive31(Character& owner);
//     static std::shared_ptr<Skill> CreateActive3A(Character& owner);
//     static std::shared_ptr<Skill> CreateActive3B(Character& owner);

//     static std::shared_ptr<Skill> CreateGodlike();
// };

// template <>
// class SkillFactory<Necromancer> {
// public:
//   static std::shared_ptr<Skill> create(const std::string& id, Character& owner) {
//     if (id == "1")    return NecromancerSkillFactory::CreatePassive();
//     if (id == "1.1")  return NecromancerSkillFactory::CreatePassive1();
//     if (id == "1A")   return NecromancerSkillFactory::CreatePassiveA();
//     if (id == "1B")   return NecromancerSkillFactory::CreatePassiveB();

//     if (id == "2")    return NecromancerSkillFactory::CreateActive1(owner);
//     if (id == "2.1")  return NecromancerSkillFactory::CreateActive11(owner);
//     if (id == "2A")   return NecromancerSkillFactory::CreateActive1A(owner);
//     if (id == "2B")   return NecromancerSkillFactory::CreateActive1B(owner);

//     if (id == "3")    return NecromancerSkillFactory::CreateActive2(owner);
//     if (id == "3.1")  return NecromancerSkillFactory::CreateActive21(owner);
//     if (id == "3A")   return NecromancerSkillFactory::CreateActive2A(owner);
//     if (id == "3B")   return NecromancerSkillFactory::CreateActive2B(owner);

//     if (id == "4")    return NecromancerSkillFactory::CreateActive3(owner);
//     if (id == "4.1")  return NecromancerSkillFactory::CreateActive31(owner);
//     if (id == "4A")   return NecromancerSkillFactory::CreateActive3A(owner);
//     if (id == "4B")   return NecromancerSkillFactory::CreateActive3B(owner);

//     if (id == "5")    return NecromancerSkillFactory::CreateGodlike();

//     throw std::invalid_argument("Unknown skill ID for Necromancer: " + id);
//   }
// };

// #endif