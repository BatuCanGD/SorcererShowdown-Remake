#pragma once
#include "../Components/Characters.hpp"

namespace ChSystem {
    inline void Kill(Character& c){
        c.stats.health.current = std::numeric_limits<double>::lowest();
        c.stats.health.modifiers.push_back({.multiplicative = 0.0});
    }
}