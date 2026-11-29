#pragma once
#include "Battlefield.hpp"
#include <vector>
#include <memory>

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Resources {
    void Tick(CharacterContainer& cc);
    void ApplyModifiers(Character& c);
}