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