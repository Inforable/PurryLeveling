#ifndef _SKILL_TREE_HPP
#define _SKILL_TREE_HPP

#include "skill/SkillNode.hpp"
#include "skill/skillFactory/SkillFactory.hpp"
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <memory>

class Character;
class SkillTree {   
private:
    std::string characterClass;
    std::unordered_map<std::string, SkillNode> nodes;
    std::unordered_set<std::string> unlockedSkills;

public:
    // Constructor takes character class to load appropriate skill data
    SkillTree(const std::string& characterClass);
    SkillTree(const std::string& characterClass, Character& owner);
    
    // Load skills for the specific class
    template<typename Factory>
    void BuildTree(Character& owner) {
        AddBranch("2",
            Factory::create("2", owner),
            Factory::create("2.1", owner),
            Factory::create("2A", owner),
            Factory::create("2B", owner));

        AddBranch("3",
            Factory::create("3", owner),
            Factory::create("3.1", owner),
            Factory::create("3A", owner),
            Factory::create("3B", owner));

        AddBranch("4",
            Factory::create("4", owner),
            Factory::create("4.1", owner),
            Factory::create("4A", owner),
            Factory::create("4B", owner));

        // Passive branch (id "1")
        AddBranch("1",
            Factory::create("1", owner),
            Factory::create("1.1", owner),
            Factory::create("1A", owner),
            Factory::create("1B", owner));

        // Godlike node (ID "5")
        SkillNode godlike("5", 4, Factory::create("5", owner));
        godlike.AddPrerequisite("4");
        AddSkillNode(godlike);
    }

    void LoadSkills(Character& owner);

    // Skill tree operations
    bool UnlockSkill(const std::string& skillId, Character& owner);
    bool IsSkillUnlocked(const std::string& skillId) const;
    bool CanUnlockSkill(const std::string& skillId, const Character& owner) const;
    
    // Node management
    void AddSkillNode(const SkillNode& node);
    SkillNode* GetSkillNode(const std::string& skillId);
    const SkillNode* GetSkillNode(const std::string& skillId) const;
    
    // Points management
    bool HasEnoughPoints(const std::string& skillId, const Character& owner) const;
    
    // Character class
    const std::string& GetCharacterClass() const;
    
    // Utility methods
    std::vector<std::string> GetAvailableSkillsName(Character& owner) const;
    std::vector<std::shared_ptr<Skill>> GetAvailableSkills(const Character& owner) const;
    void Reset(); // Reset all unlocked skills


    /**
     * @brief Adds a 4-node skill branch to the skill tree.
     *
     * @param id        The base ID of the branch (e.g., "1", "2"). Will auto-generate nodes:
     *                  - root:      id
     *                  - upgrade:   id.1
     *                  - child A:   idA
     *                  - child B:   idB
     *
     * @param root      The base skill (tier 1) of this branch.
     * @param upRoot    The upgraded version of the root skill (tier 2).
     * @param childA    First advanced choice skill (tier 3) replacing upRoot. Excludes childB.
     * @param childB    Second advanced choice skill (tier 3) replacing upRoot. Excludes childA.
     *
     * @details
     * Automatically wires up prerequisites and replaces relationships:
     * - upRoot requires root.
     * - childA and childB require upRoot and exclude each other.
     * - upRoot replaces root, childA/B replace upRoot.
     * - If `id` is numeric and greater than 1, root will require the previous numeric ID (e.g., "2" → "1").
     * - If `id == "1"`, root will cost 0 points (for passive tree); otherwise, 1.
     */
    void AddBranch(const std::string& id, std::shared_ptr<Skill> root, std::shared_ptr<Skill> upRoot, 
        std::shared_ptr<Skill> childA, std::shared_ptr<Skill> childB);

    void SaveSkillTree(std::ofstream& out) const;

    void LoadSkillTree(std::ifstream& in);
};

#endif