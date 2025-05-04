#pragma once

#include "unit/Unit.hpp"

class HiddenEffect;
class TauntEffect;

template<typename T>
bool hasEffect(const Unit& unit);

template<typename T>
std::shared_ptr<T> getEffect(const Unit& unit);
inline bool isHidden(const Unit& unit);

inline bool isTaunting(const Unit& unit);