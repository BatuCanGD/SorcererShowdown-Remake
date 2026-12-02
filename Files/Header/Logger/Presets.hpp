#pragma once
#include "../Components/Technique.hpp"
#include <cstdint>
#include <memory>
#include <vector>

struct Character;

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Presets {
    enum class Detail : std::uint8_t { Normal, Extra };
    namespace present {
        void character(const Character& c);
        void technique(const Innate::Technique& tech);
    }
    namespace log {
        void death(const CharacterContainer cc);
    }
}