#include "skill/SkillTree.hpp"
#include <stack>

SkillTree::SkillTree(SkillTreeNode* root)
    : root(root) {}

SkillTree::SkillTree(){
  //SkillTreeNode* adr = (SkillTreeNode*)malloc(sizeof(SkillTreeNode));
  //root = adr;
}

SkillTree::~SkillTree() {}

SkillTreeNode* SkillTree::getRoot() const {
    return root;
}

bool SkillTree::canUnlock(SkillTreeNode* node) const {
    return node->canUnlock();
}

bool SkillTree::unlock(SkillTreeNode* node) const {
    if (node->canUnlock()) {
        node->unlock();
        return true;
    }
    return false;
}

// void SkillTree::resetTree() {
//   // DFS traversal to reset all nodes to locked
//   std::stack<SkillTreeNode*> stack;
//   std::vector<SkillTreeNode*> visited;

//   stack.push(root);

//   while (!stack.empty()) {
//     SkillTreeNode* current = stack.top();
//     stack.pop();

//     if (std::find(visited.begin(), visited.end(), current) == visited.end()) {
//       visited.push_back(current);

//       // Force-reset unlocked flag (⚠️ hacking way, sebaiknya tambahkan setUnlocked(false))
//       current->setUnlocked(false);

//       for (SkillTreeNode* child : current->getChildren()) {
//         stack.push(child);
//       }
//     }
//   }
// }