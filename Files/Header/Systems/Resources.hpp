#pragma once
#include "Battlefield.hpp"
#include "../Components/Vitals/Base.hpp"
#include <vector>
#include <memory>

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Resources {
    void Tick(CharacterContainer& cc);
    void ApplyStat(Base::Stat& stat, double& modified_stat);
    void ApplyModifiers(Character& c);
}