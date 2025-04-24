#ifndef _SKILL_TREE_HPP
#define _SKILL_TREE_HPP

#include "skill/SkillTreeNode.hpp"

class SkillTree {
private:
    SkillTreeNode* root;

public:
  SkillTree();
  SkillTree(SkillTreeNode* root);
  ~SkillTree();

  SkillTreeNode* getRoot() const;

  // Operasi navigasi / aksi
  bool canUnlock(SkillTreeNode* node) const;
  bool unlock(SkillTreeNode* node) const;
  // void resetTree(); // optional
};

#endif