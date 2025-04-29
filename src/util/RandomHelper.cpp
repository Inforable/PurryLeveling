#include "util/RandomHelper.hpp"

std::mt19937 RandomUtil::rng;

void RandomUtil::init() {
  std::random_device rd;
  rng.seed(rd());
}

int RandomUtil::getInt(int min, int max) {
  std::uniform_int_distribution<int> dist(min, max);
  return dist(rng);
}

float RandomUtil::getFloat(float min, float max) {
  std::uniform_real_distribution<float> dist(min, max);
  return dist(rng);
}

bool RandomUtil::takeChance(int x) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(1, 100);
  return dist(gen) <= x;
}

bool RandomUtil::takeChance(float x) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_real_distribution<> dist(1, 100);
  return dist(gen) <= x;
}