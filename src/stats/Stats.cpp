#include "stats/Stats.hpp"
#include <stdexcept>

Stats::Stats() {
  // statMap sudah diinisialisasi langsung di deklarasi
}

int Stats::getStat(const std::string& key) const {
  auto it = statMap.find(key);
  if (it != statMap.end()) {
    return it->second;
  }
  throw std::invalid_argument("Invalid stat key: " + key);
}

void Stats::setStat(const std::string& key, int value) {
  auto it = statMap.find(key);
  if (it != statMap.end()) {
    it->second = value;
  } else {
    throw std::invalid_argument("Invalid stat key: " + key);
  }
}

void Stats::modifyStat(const std::string& key, int delta) {
  auto it = statMap.find(key);
  if (it != statMap.end()) {
    it->second += delta;
  } else {
    throw std::invalid_argument("Invalid stat key: " + key);
  }
}

bool Stats::hasStat(const std::string& key) const {
  return statMap.count(key) > 0;
}

Stats Stats::operator+(const Stats& other) const {
  Stats result = *this;
  for (const auto& [key, value] : other.statMap) {
    if (result.statMap.count(key)) {
      result.statMap[key] += value;
    }
  }
  return result;
}

Stats& Stats::operator+=(const Stats& other) {
  for (const auto& [key, value] : other.statMap) {
    if (statMap.count(key)) {
      statMap[key] += value;
    }
  }
  return *this;
}