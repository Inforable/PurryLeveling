#include "unit/mob/Minion.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/DoomEffect.hpp"

/**
 * Represents a temporary summoned unit controlled by another Unit (summoner).
 * 
 * Minions are spawned by certain skills and last for a limited number of turns.
 * Their stats (HP, damage, speed) are derived from the summoner’s INT and SPD.
 * 
 * Minion behavior is determined by its `type`:
 * 
 * Type 1: 50% INT HP, 50% INT DMG, 50% SPD, 2-turn duration  
 * Type 2: 75% INT HP, 75% INT DMG, 75% SPD, 2-turn duration  
 * Type 3: 100% INT HP, 100% INT DMG, 75% SPD, 2-turn duration explodes on death, dealing 100% INT to all enemies  
 * Type 4: 100% INT HP, 100% INT DMG, 50% SPD, lasts forever
 */


/**
     * @brief Constructs a minion with the given type and a reference to its summoner.
     * 
     * @param summoner The Unit that summoned this minion.
     * @param type The type of minion (1 to 4), which determines its stats and behavior.
     */
Minion::Minion(Unit* summoner, int type) : type(type) {
    name = "Minion";
    level = summoner->getLevel();
    extraStats = Stats::zero();
    currentHP = baseStats.getHPM();
    currentMP = baseStats.getMPM();
    
    switch (type) {
        case 1:
            baseStats = summoner->getEffectiveStats()*0.5;
            //TODO: TAMBAHIN EFEK DOOM 2 TURN IMMUTABLE
            setDoom(2);
            break;
        case 2:
            baseStats = summoner->getEffectiveStats()*0.75;
            baseStats.setSPD(baseStats.getSPD()*0.5/0.75);
            setDoom(2);
            break;
            //TODO: TAMBAHIN EFEK DOOM 2 TURN IMMUTABLE
        case 3:
            baseStats = summoner->getEffectiveStats()*1;
            baseStats.setSPD(baseStats.getSPD()*0.5);
            setDoom(2);
            break;
            //TODO: TAMBAHIN EFEK DOOM 2 TURN IMMUTABLE
            //TODO: TAMBAHIN EFEK MELETUP KALO MATI
        case 4:
            baseStats = summoner->getEffectiveStats();
            baseStats.setSPD(baseStats.getSPD()*0.5);
            break;
        
    }
    setCurrentHP(baseStats.getHPM());
    setCurrentMP(baseStats.getMPM());
}

    /**
     * @brief Destructor for cleanup.
     */
Minion::~Minion() {

}

    /**
     * @brief Executes the minion's attack behavior.
     * 
     * @param target The Unit to attack.
     */
void Minion::attack(Unit *target) {
    battleManager->notifyBasicAttack(this, target);
    int damage = getEffectiveStats().getSTR();
    damage = this->onDamageGiven(target, damage, true);
    damage = target->onDamageTaken(this, damage, true);
}

bool Minion::onTurnStart() {
    if (!Unit::onTurnStart()) return false;
    auto& enemies = battleManager->getMobUnits();
    int idx = RandomUtil::getInt(0, enemies.size() - 1);
    attack(enemies.at(idx));
}

void Minion::setDoom(int duration) {
    addEffect(std::make_unique<DoomEffect>("Doomed", "An imperfect minion, bound to fade after" + std::to_string(duration) + " turns", 2, true));
}
