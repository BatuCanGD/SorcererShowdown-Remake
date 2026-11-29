#pragma once
#include "Battlefield.hpp"
#include <vector>
#include <memory>

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace ResourceSystem {
    void Tick(CharacterContainer& cc);
}