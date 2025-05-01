#include "../../include/mob/MobLoot.hpp"

MobLoot::MobLoot(string mobName, string itemId, float probability) : mobName(mobName), itemId(itemId), probability(probability) {
}

string MobLoot::getMobName() const {
    return mobName;
}

string MobLoot::getItemId() const {
    return itemId;
}

float MobLoot::getProbability() const {
    return probability;
}