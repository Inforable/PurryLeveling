#ifndef _SKILL_TREE_NODE_HPP
#define _SKILL_TREE_NODE_HPP

#include "skill/Skill.hpp"
#include <vector>

class SkillTreeNode {
private:
  Skill* skill;
  std::vector<SkillTreeNode*> children;
  std::vector<SkillTreeNode*> parents;
  bool unlocked;

public:
  SkillTreeNode(Skill* skill);
  ~SkillTreeNode();

  Skill* getSkill() const;
  
  void addChild(SkillTreeNode* child);
  void addParent(SkillTreeNode* parent);

  const std::vector<SkillTreeNode*>& getChildren() const;
  const std::vector<SkillTreeNode*>& getParents() const;

  bool canUnlock() const;
  void unlock();
  void setUnlocked(bool val);
  bool isUnlocked() const;
};

#endif