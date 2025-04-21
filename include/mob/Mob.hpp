#ifndef _MOB_HPP
#define _MOB_HPP

#include <SFML/Graphics.hpp>
#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include "gui/Animation.hpp"

#include <vector>

class Mob : public Unit
{
protected:
    int baseExpReward;
    std::vector<Item *> lootTable;
    bool rageActive;

    Animation idleAnim;

public:
    Mob(std::string name, int level, int baseExp);
    virtual ~Mob();

    virtual void attack(Unit *target) override;
    virtual void useSkill(Skill *skill, Unit *target) override;
    virtual void reset() override;

    int getExpReward() const;
    std::vector<Item *> getLoot() const;
    void triggerRage();
    bool isRageActive() const;

    // buat animation
    void initIdle(const std::string &folder, const std::string &base, int count, float fps, float displaySize);
    void updateIdle(float dt) { idleAnim.update(dt); }
    void drawIdle(sf::RenderWindow &w) { idleAnim.draw(w); }
};

#endif