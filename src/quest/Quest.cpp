#include "Quest.hpp"

using namespace std;

Quest::Quest()
    : questID(0), questName("quest"), dungeonKey("fKey"), isTaken(false), isActive(false), isCompleted(false) {}

Quest::Quest(int qID, string name, string key)
    : questID(qID), questName(name), dungeonKey(key), isTaken(false), isActive(false), isCompleted(false) {}