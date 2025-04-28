#ifndef _SKILL_TREE_HPP
#define _SKILL_TREE_HPP
#include <unordered_map>
#include <memory>
#include <vector>
#include <string>
#include "skill/Skill.hpp"
#include "skill/SkillTreeNode.hpp"

class SkillTree {
  private:
      std::vector<std::pair<std::shared_ptr<Skill>, bool>> allSkills;
      std::unordered_map<int, int> dependencies;
      SkillTreeNode* root;
  
  public:
      SkillTree();
      SkillTree(std::string name);
      SkillTree(SkillTreeNode* root);
      ~SkillTree();
      std::vector<std::shared_ptr<Skill>> getUnlockedSkills();
      bool unlock(SkillTreeNode* node) const;
      bool canUnlock(SkillTreeNode* node) const;
      SkillTreeNode* getRoot() const;
};
  

#endif