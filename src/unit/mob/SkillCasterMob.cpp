// #include "mob/SkillCasterMob.hpp"
// #include <iostream>

// SkillCasterMob::SkillCasterMob(std::string name, int level, int baseExp)
//     : Mob(name, level, baseExp) {}

// SkillCasterMob::~SkillCasterMob() {}

// void SkillCasterMob::addSkill(std::shared_ptr<Skill> skill) {
//   if (skills.size() < CREEP_MAX_SKILLS) {
//     skills.push_back(skill);
//   } else {
//     std::cerr << "[SkillCasterMob] Cannot add more than "<< CREEP_MAX_SKILLS <<" skills.\n";
//   }
// }

// std::shared_ptr<Skill> SkillCasterMob::getSkill(int index) const {
//   if (index >= 0 && index < skills.size()) {
//       return skills[index];
//   }
//   return nullptr;
// }

// int SkillCasterMob::getSkillCount() const {
//   return skills.size();
// }

// void SkillCasterMob::castSkill(int index, Unit* target) {
//   std::shared_ptr<Skill> skill = getSkill(index);
//   if (skill) {
//     skill->cast(this, target); // pastikan method Skill::cast ada dan menerima caster + target
//     std::cout << name << " casts " << skill->getName()
//               << " on " << target->getName() << "!\n";
//   } else {
//     std::cerr << "[SkillCasterMob] Invalid skill index: " << index << "\n";
//   }
// }

// void SkillCasterMob::reset() {
//     fullHeal();
//     fullRestore();
//     activeEffects.clear();
// }