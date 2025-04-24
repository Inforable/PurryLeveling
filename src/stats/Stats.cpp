#include "stats/Stats.hpp"

// Default constructor
Stats::Stats()
    : STR(105), INT(105), SPD(21), ARM(0), WRD(0),
      HPM(315), HPR(21), MPM(315), MPR(14) {}

Stats Stats::zero() {
    return Stats(0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// User-defined constructor
Stats::Stats(int str, int intl, int spd, int arm, int wrd,
             int hpm, int hpr, int mpm, int mpr)
    : STR(str), INT(intl), SPD(spd), ARM(arm), WRD(wrd),
      HPM(hpm), HPR(hpr), MPM(mpm), MPR(mpr) {}

Stats::Stats(int level) : Stats() {
    int baseSPD = 20 + std::min(10, level) + 2 * std::max(0, level - 10);

    SPD = baseSPD;
    STR = INT = baseSPD * 5;
    HPM = MPM = baseSPD * 15;

    // Armor & warding mulai dari level 5 ke atas
    ARM = WRD = std::max(0, level - 5);

    // Regenerasi konstan per level
    HPR = level / 2 + 1;
    MPR = level / 3 + 1;
}

// // Copy constructor
// Stats::Stats(const Stats& other)
//     : STR(other.STR), INT(other.INT), SPD(other.SPD), ARM(other.ARM), WRD(other.WRD), HPM(other.HPM), HPR(other.HPR), MPM(other.MPM), MPR(other.MPR) {}


// Operator overloads
Stats Stats::operator+(const Stats& other) const {
    return Stats(
        STR + other.STR,
        INT + other.INT,
        SPD + other.SPD,
        ARM + other.ARM,
        WRD + other.WRD,
        HPM + other.HPM,
        HPR + other.HPR,
        MPM + other.MPM,
        MPR + other.MPR
    );
}

Stats& Stats::operator+=(const Stats& other) {
    STR += other.STR;
    INT += other.INT;
    SPD += other.SPD;
    ARM += other.ARM;
    WRD += other.WRD;
    HPM += other.HPM;
    HPR += other.HPR;
    MPM += other.MPM;
    MPR += other.MPR;
    return *this;
}

// Getters
int Stats::getSTR() const { return STR; }
int Stats::getINT() const { return INT; }
int Stats::getSPD() const { return SPD; }
int Stats::getARM() const { return ARM; }
int Stats::getWRD() const { return WRD; }
int Stats::getHPM() const { return HPM; }
int Stats::getHPR() const { return HPR; }
int Stats::getMPM() const { return MPM; }
int Stats::getMPR() const { return MPR; }

// Setters
void Stats::setSTR(int val) { STR = val; }
void Stats::setINT(int val) { INT = val; }
void Stats::setSPD(int val) { SPD = val; }
void Stats::setARM(int val) { ARM = val; }
void Stats::setWRD(int val) { WRD = val; }
void Stats::setHPM(int val) { HPM = val; }
void Stats::setHPR(int val) { HPR = val; }
void Stats::setMPM(int val) { MPM = val; }
void Stats::setMPR(int val) { MPR = val; }