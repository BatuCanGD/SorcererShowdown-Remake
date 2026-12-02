#pragma once
#include <memory>
#include <vector>

struct Character;
using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Preset {
    namespace Intro {
        void Char(const Character& c);
    }
    void LogDeath(const CharacterContainer cc);
}