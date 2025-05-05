#include "unit/stats/Stats.hpp"

// Default constructor
Stats::Stats()
    : STR(105), INT(105), SPD(21), ARM(0), WRD(0),
      HPM(315), HPR(21), MPM(315), MPR(14), DGC(2) {}

Stats Stats::zero() {
    return Stats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// User-defined constructor
Stats::Stats(int str, int intl, int spd, int arm, int wrd,
             int hpm, int hpr, int mpm, int mpr, int dgc)
    : STR(str), INT(intl), SPD(spd), ARM(arm), WRD(wrd),
      HPM(hpm), HPR(hpr), MPM(mpm), MPR(mpr), DGC(dgc) {}

Stats::Stats(int level) : Stats() {
    float scale = static_cast<float>(level) / 100.0f;

    SPD = 21 + static_cast<int>(25 * scale);
    STR = INT = 105 + static_cast<int>(1400 * scale);
    HPM = MPM = 315 + static_cast<int>(11700 * scale);

    ARM = WRD = static_cast<int>(scale * 40);

    HPR = 21 + static_cast<int>(480 * scale * scale); // 21 → 501
    MPR = 14 + static_cast<int>(486 * scale * scale); // 14 → 500

    DGC = static_cast<int>(2 + (scale * 8));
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
        MPR + other.MPR,
        DGC + other.DGC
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
    DGC += other.DGC;
    return *this;
}

Stats Stats::operator/(int divisor) const {
    if (divisor == 0)
        throw std::runtime_error("Division by zero in Stats::operator/");
    return Stats(
        STR / divisor,
        INT / divisor,
        SPD / divisor,
        ARM / divisor,
        WRD / divisor,
        HPM / divisor,
        HPR / divisor,
        MPM / divisor,
        MPR / divisor,
        DGC / divisor
    );
}

Stats& Stats::operator/=(int divisor) {
    if (divisor == 0)
        throw std::runtime_error("Division by zero in Stats::operator/=");
    STR /= divisor;
    INT /= divisor;
    SPD /= divisor;
    ARM /= divisor;
    WRD /= divisor;
    HPM /= divisor;
    HPR /= divisor;
    MPM /= divisor;
    MPR /= divisor;
    DGC /= divisor;
    return *this;
}

Stats Stats::operator*(float multiplier) const {
    return Stats(
        static_cast<int>(STR * multiplier),
        static_cast<int>(INT * multiplier),
        static_cast<int>(SPD * multiplier),
        static_cast<int>(ARM * multiplier),
        static_cast<int>(WRD * multiplier),
        static_cast<int>(HPM * multiplier),
        static_cast<int>(HPR * multiplier),
        static_cast<int>(MPM * multiplier),
        static_cast<int>(MPR * multiplier),
        static_cast<int>(DGC * multiplier)
    );
}

Stats& Stats::operator*=(float multiplier) {
    STR = static_cast<int>(STR * multiplier);
    INT = static_cast<int>(INT * multiplier);
    SPD = static_cast<int>(SPD * multiplier);
    ARM = static_cast<int>(ARM * multiplier);
    WRD = static_cast<int>(WRD * multiplier);
    HPM = static_cast<int>(HPM * multiplier);
    HPR = static_cast<int>(HPR * multiplier);
    MPM = static_cast<int>(MPM * multiplier);
    MPR = static_cast<int>(MPR * multiplier);
    DGC = static_cast<int>(DGC * multiplier);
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
float Stats::getDGC() const { return DGC; }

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
void Stats::setDGC(int val) { DGC = val; }

void Stats::setBonusStats(const std::string& atr, float bonus) {
    if (atr == "STR") STR += static_cast<int>(bonus);
    else if (atr == "INT") INT += static_cast<int>(bonus);
    else if (atr == "SPD") SPD += static_cast<int>(bonus);
    else if (atr == "ARM") ARM += static_cast<int>(bonus);
    else if (atr == "WRD") WRD += static_cast<int>(bonus);
    else if (atr == "HPM") HPM += static_cast<int>(bonus);
    else if (atr == "HPR") HPR += bonus;
    else if (atr == "MPM") MPM += static_cast<int>(bonus);
    else if (atr == "MPR") MPR += bonus;
    else if (atr == "DGC") DGC += bonus;
    else {
        throw std::invalid_argument("Invalid attribute name: " + atr);
    }
}

float Stats::getScale(int level){
    if (level <= 0) {
        throw std::runtime_error("Invalid level passed to Stats::getScale()");
    }
    return static_cast<float>(level) / 100.0f;
}