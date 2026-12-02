#pragma once
#include "Battlefield.hpp"
#include "../Components/Vitals/Base.hpp"
#include <vector>
#include <memory>

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Resources {
    void tick(CharacterContainer& cc);
    void applyStat(Base::Stat& stat, double& modified_stat);
    void applyModifiers(Character& c);
}