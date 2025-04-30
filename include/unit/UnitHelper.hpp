#pragma once

#include "Unit.hpp"
#include "effect/lasting/HiddenEffect.hpp"

template<typename T>
bool hasEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getActiveEffects()) {
        if (std::dynamic_pointer_cast<T>(eff)) return true;
    }
    return false;
}

template<typename T>
std::shared_ptr<T> getEffect(const Unit& unit) {
    for (const auto& [key, eff] : unit.getActiveEffects()) {
        if (auto ptr = std::dynamic_pointer_cast<T>(eff)) {
            return ptr;
        }
    }
    return nullptr;
}

inline bool isHidden(const Unit& unit) {
    return hasEffect<HiddenEffect>(unit);
}