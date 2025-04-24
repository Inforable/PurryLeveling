#ifndef _STATS_HPP
#define _STATS_HPP

#include <map>
#include <string>
#include <stdexcept>

class Stats {
  private:
    std::map<std::string, int> statMap {
      {"STR", 0}, // strength
      {"INT", 0}, // intelligence
      {"SPD", 0}, // speed
      {"ARM", 0}, // armor
      {"WRD", 0}, // warding
      {"CR%", 0}, // crit chance
      {"DG%", 0}, // dodge chance
      {"HPM", 0}, // hp max
      {"HPR", 0}, // hp regen
      {"MPM", 0}, // mp max
      {"MPR", 0}, // mp regen
    };

  public:
    Stats(); // default constructor

    int getStat(const std::string& key) const;
    void setStat(const std::string& key, int value);
    void modifyStat(const std::string& key, int delta);
    bool hasStat(const std::string& key) const;

    // Combine two Stats
    Stats operator+(const Stats& other) const;
    Stats& operator+=(const Stats& other);
};

#endif