#pragma once

#include "Unit.hpp"

class HiddenEffect;

template<typename T>
bool hasEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getEffects()) {
        if (dynamic_cast<T*>(eff)) return true;
    }
    return false;
}

template<typename T>
T* getEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getEffects()) {
        if (auto ptr = dynamic_cast<T*>(eff)) {
            return ptr;
        }
    }
    return nullptr;
}

inline bool isHidden(const Unit& unit) {
    return hasEffect<HiddenEffect>(unit);
}