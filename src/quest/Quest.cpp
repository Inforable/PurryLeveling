#include "Quest.hpp"

using namespace std;

Quest::Quest()
    : questID(0), questName("quest"), dungeonKey("fKey") {}

Quest::Quest(int qID, string name, string key)
    : questID(qID), questName(name), dungeonKey(key) {}