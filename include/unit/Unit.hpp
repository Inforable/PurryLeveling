#ifndef _UNIT_HPP
#define _UNIT_HPP

#include <string>
#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include <utility>
#include "skill/Skill.hpp"
#include "effect/Effect.hpp"
#include "gui/Animation.hpp"
#include "stats/Stats.hpp"

class Unit
{
protected:
    // Nama entitas (bisa karakter atau mob)
    std::string name;

    // Level unit, memengaruhi scaling stat & damage
    // Mob juga punya level (Konvensi aja)
    int level;

    // Daftar efek aktif (buff/debuff) pada unit
    std::vector<Effect *> activeEffects;

    // Base stats yang linear dengan level
    Stats baseStats;

    // Modifier stats dari item, debuff, atau buff
    Stats extraStats;

    int currentHP, currentMP;

    // Idle animation
    Animation idleAnim;

public:
    Unit(std::string name, int level);
    virtual ~Unit();

    std::string getName() const;
    int getLevel() const;
    int getCurrentHP() const;
    int getMaxHP() const;
    int getCurrentMana() const;
    int getMaxMana() const;

    void setCurrentHP(int hp);
    void setCurrentMP(int mp);
    void setLevel(int lvl);
    void setName(const std::string& n);

    void fullHeal();        // currentHP = MaxHP
    void fullRestore();     // currentMP = MaxMP

    void clampHP();         // pembatas HP
    void clampMP();         // pembatas MP

    bool isDead() const;

    void takeDamage(int amount);
    void heal(int amount);
    void restoreMana(int amount);

    void addEffect(Effect *effect);
    void removeEffect(const std::string &effectName);

    Stats getEffectiveStats() const;


    // Di-override Turunan

    // Attack dasar ke target
    virtual void attack(Unit *target) = 0;

    // Reset state unit (efek, summon, rage, dll)
    virtual void reset() = 0;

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
    void drawIdle(sf::RenderWindow &w) { idleAnim.draw(w); }
};

#endif