#pragma once

#include "Unit.hpp"

class HiddenEffect;

template<typename T>
bool hasEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getActiveEffects()) {
        if (dynamic_cast<T*>(eff.get())) return true;
    }
    return false;
}

template<typename T>
T* getEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getActiveEffects()) {
        if (auto ptr = dynamic_cast<T*>(eff.get())) {
            return ptr;
        }
    }
    return nullptr;
}

inline bool isHidden(const Unit& unit) {
    return hasEffect<HiddenEffect>(unit);
}