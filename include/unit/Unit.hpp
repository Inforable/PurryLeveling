#pragma once

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "gui/Animation.hpp"
#include <math.h>
#include <utility>
#include "effect/Effect.hpp"
#include "skill/skill/Skill.hpp"
#include "skill/skill/DamageSkill.hpp"
#include "stats/Stats.hpp"
#include "effect/LastingEffect.hpp"
// #include <queue>
#include "UnitHelper.hpp"

enum class Tag
{
    PLAYER, // The unit is part of the player's team
    MINION, // The unit is a minion
    ENEMY,  // The unit is part of the enemy team
};

class BattleManager;
class Unit
{
protected:
    std::string name;
    int level;
    int turnCount = 0;
    Tag tag = Tag::MINION;
    std::vector<std::shared_ptr<Skill>> skillList;

    Stats baseStats;
    Stats extraStats;
    std::map<std::string, std::shared_ptr<LastingEffect>> activeEffects; // pada setiap constructor, tambahkan : activeEffects([](std::shared_ptr<Effect> a, std::shared_ptr<Effect> b) {
                                                                         // return a->getPriority() > b->getPriority();
                                                                         // })

    int currentHP, currentMP;
    BattleManager *battleManager = nullptr;
    bool targetable = true;

    Animation idleAnim;

public:
    Unit();
    Unit(std::string name, int level);
    Unit(std::string name, int level, Tag tag);
    Unit(std::string name, int level, const Stats &baseStats);
    virtual ~Unit();

    // Info dasar
    std::string getName() const;
    int getLevel() const;

    // HP/MP
    int getCurrentHP() const;
    int getMaxHP() const;
    int getCurrentMana() const;
    int getMaxMana() const;
    int getTurnCount() const;
    Tag getTag() const;
    std::vector<std::shared_ptr<LastingEffect>> getEffects() const;
    std::vector<std::shared_ptr<Skill>> getSkills() const;
    BattleManager* getBattleManager();
    std::map<std::string, std::shared_ptr<LastingEffect>> getActiveEffects() const;

    virtual void setCurrentHP(int hp);
    void setCurrentMP(int mp);
    void setLevel(int lvl);
    void setName(const std::string& n);
    void setTag(const Tag& t);
    void setTargetable(bool targetable);
    void setTurnCount(int turnCount);
    void modifyUnitINT(int val) { this->extraStats.setINT(val - this->getBaseStats().getINT()); }
    void modifyUnitDGC(int val) { this->extraStats.setDGC(val - this->getBaseStats().getDGC()); }
    void modifyUnitSTR(int val) { this->extraStats.setSTR(val - this->getBaseStats().getSTR()); }

    void fullHeal();
    void fullRestore();
    void clampHP();
    void clampMP();
    bool isDead() const;

    // Akses stats
    Stats getBaseStats() const;
    Stats getExtraStats() const;
    Stats getEffectiveStats() const;

    // Efek
    // virtual void takeDamage(int amount);
    void heal(int amount);
    void restoreMana(int amount);
    void addEffect(std::shared_ptr<LastingEffect> effect);
    void removeEffect(const std::string &name);
    int dodgeAttempt(int damage);

    virtual bool useSkill(const std::string &skillName, std::vector<Unit *> target);
    void addSkill(std::shared_ptr<Skill> skill);
    void removeSkill(const std::string &skillName);
    virtual float computeMultiplier(std::shared_ptr<Skill> skill);

    void resetTurnCount();
    void advanceTurnCount(int add);

    // Battle
    virtual bool onTurnStart();
    virtual int onDamageTaken(Unit *caster, int damage, bool isPhysical);
    virtual int onDamageGiven(Unit* target, int damage, bool isPhysical);
    virtual int onHealTaken(Unit* caster, int healAmount);
    virtual void onTurnEnd();
    virtual bool onEffectTaken(Unit *caster, std::shared_ptr<Effect> effect);
    virtual void onEffectDispersed(bool isPurify);
    virtual void onSuccessfulSkillHit(Unit* target);
    void setBattleManager(BattleManager *battleManager);
    std::vector<Unit *> getPlayerUnits() const;
    std::vector<Unit *> getMobUnits() const;
    virtual void attack(Unit *target) = 0;

    // Idle animation
    // slice a sheet: sheetPath, full frame size, frame count, sub-region size, fps, display size
    void initIdleFromSheet(const std::string &sheetPath,
                           int frameW, int frameH, int count,
                           int subW, int subH,
                           float fps, float displaySize);

    // load individual files: folder, baseName, count, fps, displaySize
    void initIdleFromFiles(const std::string &folder,
                           const std::string &baseName,
                           int count,
                           float fps,
                           float displaySize);

    void setIdlePosition(float x, float y) { idleAnim.setPosition(x, y); }
    void setIdleScale(float s) { idleAnim.setScale(s); }
    void updateIdle(float dt) { idleAnim.update(dt); }
    void drawIdle(sf::RenderTarget &w) { idleAnim.draw(w); }
    sf::Vector2f getIdlePosition() const { return idleAnim.getPosition(); }
    void setIdleOrigin(float ox, float oy);
    sf::Sprite &getIdleSprite() { return idleAnim.sprite; }

    sf::Vector2f getIdleScale() const { return idleAnim.getScale(); }
};