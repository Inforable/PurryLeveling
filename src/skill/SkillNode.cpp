#include "skill/SkillNode.hpp"

    // std::string id;                         // "1", "1.1", "1A", etc.
    // std::string name;                       // Display name
    // std::string description;                // What the skill does
    // int masteryCost;                        // The red numbers (skill points cost)
    // bool isActive;                          // Whether player has this skill
    // std::vector<std::string> prerequisites; // Skills needed before unlocking
    // std::vector<std::string> exclusions;    // Skills that become unavailable if chosen
    // std::string replacesSkill;              // ID of skill this replaces (if any)
    // std::shared_ptr<Skill> skillEffect;     // The actual effect/ability this node grants

// Constructor

SkillNode::SkillNode()
    : id(""), masteryCost(0), isActive(false), skillEffect(nullptr) {}
SkillNode::SkillNode(const std::string& id, int masteryCost):
    id(id), masteryCost(masteryCost), isActive(false), skillEffect(nullptr){}

SkillNode::SkillNode(const std::string& id, int masteryCost, std::shared_ptr<Skill> skill):
    id(id), masteryCost(masteryCost), isActive(false), skillEffect(skill){}

SkillNode::SkillNode(const std::string& id, int cost,
        const std::vector<std::string>& prereq,
        const std::vector<std::string>& excl,
        const std::string& replaces)
      : id(id),
        masteryCost(cost),
        prerequisites(prereq),
        exclusions(excl),
        replacesSkill(replaces),
        isActive(false),
        skillEffect(nullptr)
      {}

// Getter methods
const std::string& SkillNode::GetId() const{
    return id;
}

int SkillNode::GetMasteryCost() const{
    return masteryCost;
}

bool SkillNode::IsActive() const{
    return isActive;
}

const std::vector<std::string>& SkillNode::GetPrerequisites() const {
    return prerequisites;
}
const std::vector<std::string>& SkillNode::GetExclusions() const{
    return exclusions;
}

const std::string& SkillNode::GetReplacesSkill() const {
    return replacesSkill;
}

std::shared_ptr<Skill> SkillNode::GetSkillEffect() const{
    return skillEffect;
}

// Setter methods
void SkillNode::SetActive(bool active){
    isActive = active;
}
void SkillNode::SetReplacesSkill(const std::string& skillId){
    replacesSkill = skillId;
}

void SkillNode::AddPrerequisite(const std::string& skillId){
    prerequisites.push_back(skillId);
}
void SkillNode::AddExclusion(const std::string& skillId){
    exclusions.push_back(skillId);
}
void SkillNode::SetSkillEffect(std::shared_ptr<Skill> effect){
    skillEffect = effect;
}
void SkillNode::SetMasteryCost(int mastery){
    if (mastery > 0) masteryCost = mastery;
}

// Helper methods
int SkillNode::CanBeUnlocked(const std::unordered_set<std::string>& unlockedSkills) const {
    // If already active, it can't be unlocked again
    if (GetId() == "1") return 1; // 1 auto keunlock
    
    if (isActive) { // emang udah kebuka
        return 2;
    }
    
    // Check if all prerequisites are met
    for (const std::string& prereq : prerequisites) {
        if (unlockedSkills.find(prereq) == unlockedSkills.end()) {
            return 3; // Parent belum dibuka
        }
    }
    
    // All prerequisites are met
    return 1;
}