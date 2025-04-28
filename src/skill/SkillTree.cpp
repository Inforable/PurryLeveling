<<<<<<< HEAD
#include "skill/SkillTree.hpp"
#include <fstream>
#include <iostream>
// Include any file loader you might use

SkillTree::SkillTree(const std::string& characterClass, int initialPoints)
    : characterClass(characterClass), availablePoints(initialPoints) {
    LoadSkills();
}

void SkillTree::LoadSkills() {
    // This would load from a data file based on characterClass
    // For example:
    // std::string filename = "data/skills/" + characterClass + "_skills.json";
    // LoadSkillsFromFile(filename);
    
    // For now, let's just have a placeholder
    std::cout << "Loading skills for " << characterClass << std::endl;
}

bool SkillTree::UnlockSkill(const std::string& skillId) {
    // Check if skill can be unlocked
    if (!CanUnlockSkill(skillId)) {
        return false;
    }
    
    auto* node = GetSkillNode(skillId);
    if (!node) {
        return false;
    }
    
    // Deduct points
    availablePoints -= node->GetMasteryCost();
    
    // Handle replacements (e.g., 1.1 replaces 1)
    const std::string& replacesId = node->GetReplacesSkill();
    if (!replacesId.empty() && unlockedSkills.find(replacesId) != unlockedSkills.end()) {
        auto* replacedNode = GetSkillNode(replacesId);
        if (replacedNode) {
            replacedNode->SetActive(false);
        }
    }
    
    // Handle exclusions (e.g., if you pick 1A, you can't pick 1B)
    for (const auto& exclusionId : node->GetExclusions()) {
        auto* excludedNode = GetSkillNode(exclusionId);
        if (excludedNode) {
            excludedNode->SetActive(false);
            // Optionally remove from unlocked skills if it was previously unlocked
            unlockedSkills.erase(exclusionId);
        }
    }
    
    // Mark as active and add to unlocked skills
    node->SetActive(true);
    unlockedSkills.insert(skillId);
    
    return true;
}

bool SkillTree::IsSkillUnlocked(const std::string& skillId) const {
    return unlockedSkills.find(skillId) != unlockedSkills.end();
}

bool SkillTree::CanUnlockSkill(const std::string& skillId) const {
    const auto* node = GetSkillNode(skillId);
    if (!node) {
        return false;
    }
    
    // Check if already unlocked
    if (IsSkillUnlocked(skillId)) {
        return false;
    }
    
    // Check if player has enough points
    if (!HasEnoughPoints(skillId)) {
        return false;
    }
    
    // Check prerequisites
    return node->CanBeUnlocked(unlockedSkills);
}

void SkillTree::AddSkillNode(const SkillNode& node) {
    nodes[node.GetId()] = node;
}

SkillNode* SkillTree::GetSkillNode(const std::string& skillId) {
    auto it = nodes.find(skillId);
    return (it != nodes.end()) ? &(it->second) : nullptr;
}

const SkillNode* SkillTree::GetSkillNode(const std::string& skillId) const {
    auto it = nodes.find(skillId);
    return (it != nodes.end()) ? &(it->second) : nullptr;
}

int SkillTree::GetAvailablePoints() const {
    return availablePoints;
}

void SkillTree::AddPoints(int points) {
    availablePoints += points;
}

bool SkillTree::HasEnoughPoints(const std::string& skillId) const {
    const auto* node = GetSkillNode(skillId);
    return node && availablePoints >= node->GetMasteryCost();
}

const std::string& SkillTree::GetCharacterClass() const {
    return characterClass;
}

std::vector<std::string> SkillTree::GetAvailableSkills() const {
    std::vector<std::string> availableSkills;
    for (const auto& pair : nodes) {
        const std::string& skillId = pair.first;
        if (!IsSkillUnlocked(skillId) && CanUnlockSkill(skillId)) {
            availableSkills.push_back(skillId);
        }
    }
    return availableSkills;
}

void SkillTree::Reset() {
    unlockedSkills.clear();
    for (auto& pair : nodes) {
        pair.second.SetActive(false);
    }
}

void SkillTree::AddBranch(const std::string& id, Skill* root, Skill* upRoot,
    Skill* childA, Skill* childB){
    SkillNode rootNode(id, 1, root);
    SkillNode upRootNode(id + ".1", 4, upRoot);
    SkillNode childANode(id + "A", 5, childA);
    childANode.AddExclusion(id + "B");
    SkillNode childBNode(id + "B", 5, childB);
    childBNode.AddExclusion(id + "A");

    upRootNode.AddPrerequisite(id);
    childANode.AddPrerequisite(id + ".1");
    childBNode.AddPrerequisite(id + ".1");
    upRootNode.SetReplacesSkill(id);  // 1.1 replaces 1
    childANode.SetReplacesSkill(id + ".1");
    childBNode.SetReplacesSkill(id + ".1");

    int temp = 0;
    try {
        temp = std::stoi(id);
    } catch (const std::exception&) {
        temp = 1;
    }

    if (temp > 1) {
        rootNode.AddPrerequisite(std::to_string(temp - 1));
    }

    AddSkillNode(rootNode);
    AddSkillNode(upRootNode);
    AddSkillNode(childANode);
    AddSkillNode(childBNode);
}
=======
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
>>>>>>> e2dca92d1c26bbff2a40b94721c7eecab5968bea
