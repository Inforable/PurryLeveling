#ifndef _SKILL_TREE_HPP
#define _SKILL_TREE_HPP

#include "skill/SkillNode.hpp"
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <memory>

class SkillTree {   
private:
    std::string characterClass;
    std::unordered_map<std::string, SkillNode> nodes;
    std::unordered_set<std::string> unlockedSkills;
    int availablePoints;

public:
    // Constructor takes character class to load appropriate skill data
    SkillTree(const std::string& characterClass, int initialPoints = 0);
    
    // Load skills from data files for the specific class
    void LoadSkills();
    
    // Skill tree operations
    bool UnlockSkill(const std::string& skillId);
    bool IsSkillUnlocked(const std::string& skillId) const;
    bool CanUnlockSkill(const std::string& skillId) const;
    
    // Node management
    void AddSkillNode(const SkillNode& node);
    SkillNode* GetSkillNode(const std::string& skillId);
    const SkillNode* GetSkillNode(const std::string& skillId) const;
    
    // Points management
    int GetAvailablePoints() const;
    void AddPoints(int points);
    bool HasEnoughPoints(const std::string& skillId) const;
    
    // Character class
    const std::string& GetCharacterClass() const;
    
    // Utility methods
    std::vector<std::string> GetAvailableSkillsName() const;
    std::vector<std::shared_ptr<Skill>> GetAvailableSkills() const;
    void Reset(); // Reset all unlocked skills

    void AddBranch(const std::string& id, std::shared_ptr<Skill> root, std::shared_ptr<Skill> upRoot, 
        std::shared_ptr<Skill> childA, std::shared_ptr<Skill> childB);
};

#endif