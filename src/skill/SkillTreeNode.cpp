#include "skill/SkillTreeNode.hpp"

SkillTreeNode::SkillTreeNode(Skill* skill)
  : skill(skill), unlocked(false) {}

bool SkillTreeNode::canUnlock() const {
  for (SkillTreeNode* parent : parents) {
    if (!parent->unlocked) return false;
  }
  return true;
}

void SkillTreeNode::unlock() {
  unlocked = true;
}

void SkillTreeNode::addChild(SkillTreeNode* child) {
  children.push_back(child);
}

void SkillTreeNode::addParent(SkillTreeNode* parent) {
  parents.push_back(parent);
}