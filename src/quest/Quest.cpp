#include "quest/Quest.hpp"

using namespace std;

Quest::Quest()
    : questID(0), questName("Quest"), dungeonKey(""), level(1),
      description(""), objectives(), rewards(), status(QuestStatus::Available) {
}

Quest::Quest(int qID,
             const string& name,
             const string& key,
             int lvl,
             const string& desc,
             const vector<string>& objs,
             const vector<string>& rwd)
    : questID(qID), questName(name), dungeonKey(key), level(lvl),
      description(desc), objectives(objs), rewards(rwd), status(QuestStatus::Available) {
    for (auto& o : objectives)
        objectiveProgress[o] = false;
}