#ifndef _SKILL_TREE_HPP
#define _SKILL_TREE_HPP

#include "skill/SkillTreeNode.hpp"
#include <map>
#include <string>
#include <vector>

class SkillTree {
private:
  std::map<std::string, SkillTreeNode*> nodes;

public:
  ~SkillTree();

  void addSkill(Skill* skill);
  void addDependency(const std::string& parentName, const std::string& childName);
  bool unlockSkill(const std::string& name);
  bool isUnlocked(const std::string& name) const;
  Skill* getSkill(const std::string& name) const;
  std::vector<Skill*> getUnlockableSkills() const;
};

#endif