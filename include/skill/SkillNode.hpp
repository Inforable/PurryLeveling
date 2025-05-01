#ifndef _SKILL_NODE_HPP
#define _SKILL_NODE_HPP

#include "skill/skill/Skill.hpp"
#include <vector>
#include <string>
#include <unordered_set>
#include <memory>

class SkillNode {
  private:
    std::string id;                         // "1", "1.1", "1A", etc.
    int masteryCost;                        // The red numbers (skill points cost)
    bool isActive;                          // Whether player has this skill
    std::vector<std::string> prerequisites; // Skills needed before unlocking
    std::vector<std::string> exclusions;    // Skills that become unavailable if chosen
    std::string replacesSkill;              // ID of skill this replaces (if any)
    std::shared_ptr<Skill> skillEffect;     // The actual effect/ability this node grants

  public:
    // Constructor
    SkillNode();
    SkillNode(const std::string& id, int masteryCost);
    SkillNode(const std::string& id, int masteryCost, std::shared_ptr<Skill> skill);
    SkillNode(const std::string& id, int cost,
      const std::vector<std::string>& prereq,
      const std::vector<std::string>& excl,
      const std::string& replaces);


    // Getter methods
    const std::string& GetId() const;
    int GetMasteryCost() const;
    bool IsActive() const;
    const std::vector<std::string>& GetPrerequisites() const;
    const std::vector<std::string>& GetExclusions() const;
    const std::string& GetReplacesSkill() const;
    std::shared_ptr<Skill> GetSkillEffect() const;

    // Setter methods
    void SetActive(bool active);
    void SetReplacesSkill(const std::string& skillId);
    void AddPrerequisite(const std::string& skillId);
    void AddExclusion(const std::string& skillId);
    void SetSkillEffect(std::shared_ptr<Skill> effect);
    void SetMasteryCost(int mastery);

    // Helper methods
    bool CanBeUnlocked(const std::unordered_set<std::string>& unlockedSkills) const;
};

#endif