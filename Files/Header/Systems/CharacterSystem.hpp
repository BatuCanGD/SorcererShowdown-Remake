#pragma once
#include "../Components/Characters.hpp"

namespace CharSys {
    inline void Kill(Dummy& c){
        c.stats.health.current = std::numeric_limits<double>::lowest();
        c.stats.health.modifiers.push_back({.multiplicative = 0.0});
    }
}