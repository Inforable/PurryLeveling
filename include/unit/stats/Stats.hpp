#ifndef _STATS_HPP
#define _STATS_HPP

#include <string>
#include <stdexcept>

class Stats {
protected:
    int STR; // strength
    int INT; // intelligence
    int SPD; // speed
    int ARM; // armor - phys. dmg
    int WRD; // warding - magic dmg
    int HPM; // hp max
    int HPR; // hp regen
    int MPM; // mp max
    int MPR; // mp regen
    float DGC; // dodge chance

public:
    Stats(); // default constructor
    Stats(int str, int intl, int spd, int arm, int wrd,
          int hpm, int hpr, int mpm, int mpr, int dgc);
    
    static Stats zero(); // buat stats yang semua 0
    
    // scaled with level
    Stats(int level);

    // cctor
    // Stats(const Stats& other);

    // Combine two Stats
    Stats operator+(const Stats& other) const;
    Stats& operator+=(const Stats& other);

    Stats operator/(int divisor) const;
    Stats& operator/=(int divisor);

    Stats operator*(float multiplier) const;
    Stats& operator*=(float multiplier);

    // Getters
    int getSTR() const;
    int getINT() const;
    int getSPD() const;
    int getARM() const;
    int getWRD() const;
    int getHPM() const;
    int getHPR() const;
    int getMPM() const;
    int getMPR() const;
    float getDGC() const;

    // Setters
    void setSTR(int val);
    void setINT(int val);
    void setSPD(int val);
    void setARM(int val);
    void setWRD(int val);
    void setHPM(int val);
    void setHPR(int val);
    void setMPM(int val);
    void setMPR(int val);
    void setDGC(int val);

    void setBonusStats(const std::string& atr, float bonus);
    static float getScale(int level);
};

#endif