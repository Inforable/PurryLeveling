#ifndef _DROP_TABLE_HPP
#define _DROP_TABLE_HPP

#include <vector>
#include <utility>
#include "RandomHelper.hpp"

// Generic class to represent drop tables for Item, Skill, etc

template<typename T>
class DropTable {
private:
  std::vector<std::pair<T*, float>> drops; // Pair of item + probability (0.0 to 1.0)

public:
  void addDrop(T* item, float chance) {
    drops.push_back({item, chance});
  }

  T* roll() {
    float roll = static_cast<float>(rand()) / RAND_MAX;
    float cumulative = 0.0f;

    for (const auto& [item, chance] : drops) {
      cumulative += chance;
      if (roll <= cumulative) return item;
    }

    return nullptr; // nothing dropped
  }

  std::vector<T*> rollMulti(int n) {
    std::vector<T*> results;
    for (int i = 0; i < n; ++i) {
      T* result = roll();
      if (result != nullptr) {
        results.push_back(result);
      }
    }
    return results;
  }

  std::vector<std::pair<T*, float>> getAllDrops() const {
    return drops;
  }
};

#endif