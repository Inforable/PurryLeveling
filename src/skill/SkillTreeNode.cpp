// #include "skill/SkillTreeNode.hpp"

// SkillTreeNode::SkillTreeNode(std::shared_ptr<Skill> skill)
//     : skill(skill), unlocked(false) {}

// SkillTreeNode::~SkillTreeNode() {}

// std::shared_ptr<Skill> SkillTreeNode::getSkill() const {
//     return skill;
// }

// void SkillTreeNode::addChild(SkillTreeNode* child) {
//     children.push_back(child);
//     child->addParent(this); // auto-link back
// }

// void SkillTreeNode::addParent(SkillTreeNode* parent) {
//     parents.push_back(parent);
// }

// const std::vector<SkillTreeNode*>& SkillTreeNode::getChildren() const {
//     return children;
// }

// const std::vector<SkillTreeNode*>& SkillTreeNode::getParents() const {
//     return parents;
// }

// bool SkillTreeNode::canUnlock() const {
//   for (const auto& parent : parents) {
//     if (!parent->isUnlocked()) return false;
//   }
//   return true;
// }

// void SkillTreeNode::unlock() {
//   if (canUnlock()) setUnlocked(true);
// }

// void SkillTreeNode::setUnlocked(bool val) {
//   unlocked = val;
// }

// bool SkillTreeNode::isUnlocked() const {
//   return unlocked;
// }