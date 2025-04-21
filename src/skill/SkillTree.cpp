#include "skill/SkillTree.hpp"
#include <iostream>

SkillTree::~SkillTree() {
  for (auto& [name, node] : nodes) {
    delete node;
  }
}

void SkillTree::addSkill(Skill* skill) {
  if (nodes.find(skill->getName()) == nodes.end()) {
    nodes[skill->getName()] = new SkillTreeNode(skill);
  }
}

void SkillTree::addDependency(const std::string& parentName, const std::string& childName) {
  if (nodes.find(parentName) != nodes.end() && nodes.find(childName) != nodes.end()) {
    SkillTreeNode* parent = nodes[parentName];
    SkillTreeNode* child = nodes[childName];
    parent->addChild(child);
    child->addParent(parent);
  }
}

bool SkillTree::unlockSkill(const std::string& name) {
  if (nodes.find(name) != nodes.end()) {
    SkillTreeNode* node = nodes[name];
    if (!node->unlocked && node->canUnlock()) {
      node->unlock();
      return true;
    }
  }
  return false;
}

bool SkillTree::isUnlocked(const std::string& name) const {
  auto it = nodes.find(name);
  return (it != nodes.end() && it->second->unlocked);
}

Skill* SkillTree::getSkill(const std::string& name) const {
  auto it = nodes.find(name);
  return (it != nodes.end() ? it->second->skill : nullptr);
}

std::vector<Skill*> SkillTree::getUnlockableSkills() const {
  std::vector<Skill*> result;
  for (const auto& [name, node] : nodes) {
    if (!node->unlocked && node->canUnlock()) {
      result.push_back(node->skill);
    }
  }
  return result;
}