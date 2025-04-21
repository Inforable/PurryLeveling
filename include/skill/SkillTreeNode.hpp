#ifndef _SKILL_TREE_NODE_HPP
#define _SKILL_TREE_NODE_HPP

#include "skill/Skill.hpp"
#include <vector>
#include <string>

class SkillTreeNode {
public:
  Skill* skill;
  std::vector<SkillTreeNode*> parents;
  std::vector<SkillTreeNode*> children;
  bool unlocked;

  SkillTreeNode(Skill* skill);

  bool canUnlock() const; // true jika semua parent sudah unlocked
  void unlock();
  void addChild(SkillTreeNode* child);
  void addParent(SkillTreeNode* parent);
};

#endif