#include "skill/SkillTree.hpp"
#include <fstream>
#include <iostream>
// Include any file loader you might use

SkillTree::SkillTree(const std::string& characterClass, int initialPoints)
    : characterClass(characterClass), availablePoints(initialPoints) {
    LoadSkills();
    
}

void SkillTree::LoadSkills() {
    nodes["1"] = SkillNode("1", 1, {}, {}, "");
    nodes["1.1"] = SkillNode("1.1", 4, {"1"}, {}, "");
    nodes["1A"] = SkillNode("1A", 5, {"1.1"}, {"1B"}, "1.1");
    nodes["1B"] = SkillNode("1B", 5, {"1.1"}, {"1A"}, "1.1");

    nodes["2"] = SkillNode("2", 2, {"1"}, {}, "");
    nodes["2.1"] = SkillNode("2.1", 4, {"2"}, {}, "");
    nodes["2A"] = SkillNode("2A", 5, {"2.1"}, {"2B"}, "2.1");
    nodes["2B"] = SkillNode("2B", 5, {"2.1"}, {"2A"}, "2.1");

    nodes["3"] = SkillNode("3", 1, {"2"}, {}, "");
    nodes["3.1"] = SkillNode("3.1", 4, {"3"}, {}, "");
    nodes["3A"] = SkillNode("3A", 5, {"3.1"}, {"3B"}, "3.1");
    nodes["3B"] = SkillNode("3B", 5, {"3.1"}, {"3A"}, "3.1");

    nodes["4"] = SkillNode("4", 1, {"3"}, {}, "");
    nodes["4.1"] = SkillNode("4.1", 4, {"4"}, {}, "");
    nodes["4A"] = SkillNode("4A", 5, {"4.1"}, {"4B"}, "4.1");
    nodes["4B"] = SkillNode("4B", 5, {"4.1"}, {"4A"}, "4.1");

    nodes["5"] = SkillNode("5", 4, {"4"}, {}, "");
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

std::vector<std::string> SkillTree::GetAvailableSkillsName() const {
    std::vector<std::string> availableSkills;
    for (const auto& pair : nodes) {
        const std::string& skillId = pair.first;
        if (!IsSkillUnlocked(skillId) && CanUnlockSkill(skillId)) {
            availableSkills.push_back(skillId);
        }
    }
    return availableSkills;
}

std::vector<std::shared_ptr<Skill>> SkillTree::GetAvailableSkills() const {
    std::vector<std::shared_ptr<Skill>> availableSkills;
    for (const auto& pair : nodes) {
        const std::string& skillId = pair.first;
        if (!IsSkillUnlocked(skillId) && CanUnlockSkill(skillId)) {
            availableSkills.push_back(pair.second.GetSkillEffect());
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

void SkillTree::AddBranch(const std::string& id, std::shared_ptr<Skill> root, std::shared_ptr<Skill> upRoot,
    std::shared_ptr<Skill> childA, std::shared_ptr<Skill> childB){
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
