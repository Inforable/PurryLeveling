#include "skill/SkillTree.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include "unit/character/Character.hpp"
#include "skill/skillFactory/AssassinSkillFactory.hpp"
#include "skill/skillFactory/MageSkillFactory.hpp"
#include "skill/skillFactory/FighterSkillFactory.hpp"
#include "skill/skillFactory/BerserkerSkillFactory.hpp"
#include "skill/skillFactory/NecromancerSkillFactory.hpp"
// Include any file loader you might use

SkillTree::SkillTree(const std::string& characterClass)
    : characterClass(characterClass) {
    // LoadSkills();  
}

SkillTree::SkillTree(const std::string& characterClass, Character& owner)
    : characterClass(characterClass) {
    LoadSkills(owner);
    UnlockSkill("1", owner);
}

void SkillTree::LoadSkills(Character& owner){
    if (characterClass == "Assassin") {
        BuildTree<SkillFactory<Assassin>>(owner);
    // } else if (characterClass == "Mage") {
    //     BuildTree<SkillFactory<Mage>>(owner);
    } else if (characterClass == "Fighter") {
        BuildTree<SkillFactory<Fighter>>(owner);
    } else if (characterClass == "Berserker") {
        BuildTree<SkillFactory<Berserker>>(owner);
    // } else if (characterClass == "Necromancer") {
    //     BuildTree<SkillFactory<Necromancer>>(owner);
    } else {
        throw std::invalid_argument("Unknown character class: " + characterClass);
    }
}

bool SkillTree::UnlockSkill(const std::string& skillId, Character& owner) {
    // Check if skill can be unlocked
    if (CanUnlockSkill(skillId, owner) != 1) {
        return false;
    }
    
    auto* node = GetSkillNode(skillId);
    if (!node) {
        return false;
    }
    
    // Deduct points
    owner.useMastery(node->GetMasteryCost());
    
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

int SkillTree::CanUnlockSkill(const std::string& skillId, const Character& owner) const {
    const auto* node = GetSkillNode(skillId);
    if (!node) {
        return 0; //node gaada
    }
    
    // Check if already unlocked
    if (IsSkillUnlocked(skillId)) {
        return 2; // udah dibuka
    }
    
    // Check if player has enough points
    if (!HasEnoughPoints(skillId, owner)) {
        return 4; // ga cukup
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

bool SkillTree::HasEnoughPoints(const std::string& skillId, const Character& owner) const {
    const auto* node = GetSkillNode(skillId);
    return node && (owner.getMastery() >= node->GetMasteryCost());
}

const std::string& SkillTree::GetCharacterClass() const {
    return characterClass;
}

std::vector<std::string> SkillTree::GetAvailableSkillsName(Character& owner) const {
    std::vector<std::string> availableSkills;
    for (const auto& pair : nodes) {
        const std::string& skillId = pair.first;
        if (!IsSkillUnlocked(skillId) && (CanUnlockSkill(skillId, owner) == 1)) {
            availableSkills.push_back(skillId);
        }
    }
    return availableSkills;
}

std::vector<std::shared_ptr<Skill>> SkillTree::GetAvailableSkills(const Character& owner) const {
    std::vector<std::shared_ptr<Skill>> availableSkills;
    for (const auto& pair : nodes) {
        const std::string& skillId = pair.first;
        if (!IsSkillUnlocked(skillId) && (CanUnlockSkill(skillId, owner) == 1)) {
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
    SkillNode rootNode(id, id == "1" ? 0 : 1, root);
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

void SkillTree::SaveSkillTree(std::ofstream& out) const {
    out << "class " << characterClass << "\n";
    out << "unlocked";
    for (const auto& id : unlockedSkills) {
        out << " " << id;
    }
}

void SkillTree::LoadSkillTree(std::ifstream& in) {
    unlockedSkills.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '[') break;  // end of SkillTree section
        std::istringstream iss(line);
        std::string key;
        iss >> key;

        if (key == "class") {
            iss >> characterClass;
        } else if (key == "unlocked") {
            std::string id;
            while (iss >> id) {
                if (!nodes.count(id)) {
                    std::cerr << "[SkillTree] Warning: unknown skill ID '" << id << "' in save file.\n";
                    continue;
                }
                unlockedSkills.insert(id);
                nodes[id].SetActive(true);
        
                const std::string& replaced = nodes[id].GetReplacesSkill();
                if (!replaced.empty()) {
                    unlockedSkills.erase(replaced);
                }
            }        
        }
    }
}