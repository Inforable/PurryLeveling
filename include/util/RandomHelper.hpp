#ifndef _RANDOM_HELPER_HPP
#define _RANDOM_HELPER_HPP

#include <random>

class RandomUtil {
private:
  static std::mt19937 rng;

public:
  static void init();
  static int getInt(int min, int max);
  static float getFloat(float min = 0.0f, float max = 1.0f);

  /*
      Returns true x% of the time
  */
  static bool takeChance(int x);

  static bool takeChance(float x);
};

#endif