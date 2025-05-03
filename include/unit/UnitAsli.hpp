// #ifndef _UNIT_HPP
// #define _UNIT_HPP

// #include <string>
// #include <vector>
// #include <map>
// #include <algorithm>
// #include <math.h>
// #include <SFML/Graphics.hpp>
// #include <utility>
// #include "skill/Skill.hpp"
// #include "effect/Effect.hpp"
// #include "gui/Animation.hpp"
// #include "stats/Stats.hpp"
// #include "effect/LastingEffect.hpp"
// #include <queue>

// enum class Tag {
//     PLAYER,  // The unit is part of the player's team
//     MINION,  // The unit is a minion
//     ENEMY,    // The unit is part of the enemy team
// };

// class Unit {
// protected:
//     std::string name;
//     int level;
//     int turnCount = 0;
//     Tag tag = Tag::MINION;
//     std::vector<std::shared_ptr<Skill>> skillList;

//     Stats baseStats;
//     Stats extraStats;
//     std::priority_queue<
//         std::shared_ptr<LastingEffect>, 
//         std::vector<std::shared_ptr<LastingEffect>>, 
//         bool(*)(std::shared_ptr<LastingEffect>, std::shared_ptr<LastingEffect>)
//     > activeEffects;// pada setiap constructor, tambahkan : activeEffects([](std::shared_ptr<Effect> a, std::shared_ptr<Effect> b) {
//                     //return a->getPriority() > b->getPriority(); 
//                     // })

//     int currentHP, currentMP;

//     Animation idleAnim;


// public:
//     Unit();
//     Unit(std::string name, int level);
//     Unit(std::string name, int level, const Stats& baseStats);
//     virtual ~Unit();

//     // Info dasar
//     std::string getName() const;
//     int getLevel() const;

//     // HP/MP
//     int getCurrentHP() const;
//     int getMaxHP() const;
//     int getCurrentMana() const;
//     int getMaxMana() const;
//     int getTurnCount() const;
//     Tag getTag() const;

//     void setCurrentHP(int hp);
//     void setCurrentMP(int mp);
//     void setLevel(int lvl);
//     void setName(const std::string& n);
//     void setTag(const Tag& t);

//     void fullHeal();
//     void fullRestore();
//     void clampHP();
//     void clampMP();
//     bool isDead() const;

//     // Akses stats
//     Stats getBaseStats() const;
//     Stats getExtraStats() const;
//     Stats getEffectiveStats() const;

//     // Efek
//     virtual void takeDamage(int amount);
//     void heal(int amount);
//     void restoreMana(int amount);

//     void addEffect(std::shared_ptr<LastingEffect> effect);
//     void removeEffect(const std::string& effectName);

//     virtual void useSkill(const std::string& skillName, std::vector<Unit*> target);
//     void addSkill(std::shared_ptr<Skill> skill);
//     void removeSkill(const std::string& skillName);
//     void resetTurnCount();
//     virtual void advanceTurnCount(int add);
//     virtual void onTurnStart();
//     virtual int onDamageTaken(Unit* caster, int damage);
//     virtual void onTurnEnd();
//     virtual bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect);

//     // Pure virtual (override by character/mob)
//     virtual void attack(Unit* target) = 0;

//     // Animasi idle
//     void initIdleFromSheet(const std::string& sheetPath, int frameW, int frameH, int count,
//                            int subW, int subH, float fps, float displaySize);

//     void initIdleFromFiles(const std::string& folder, const std::string& baseName,
//                            int count, float fps, float displaySize);

//     void setIdlePosition(float x, float y) { idleAnim.setPosition(x, y); }
//     void setIdleScale(float s) { idleAnim.setScale(s); }
//     void updateIdle(float dt) { idleAnim.update(dt); }
//     void drawIdle(sf::RenderTarget &w) { idleAnim.draw(w); }
//     sf::Vector2f getIdlePosition() const { return idleAnim.getPosition(); }
//     void setIdleOrigin(float ox, float oy);
//     sf::Sprite &getIdleSprite() { return idleAnim.sprite; }
// };

// #endif