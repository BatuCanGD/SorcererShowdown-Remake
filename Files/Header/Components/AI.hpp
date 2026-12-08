#pragma once
#include "Vitals/Base.hpp"
#include <cstdint>
#include <vector>
#include <optional>
#include <memory>
#include <string>

struct Character;
struct Shikigami;

using CharacterContainer = std::vector<std::unique_ptr<Character>>;
using TurnResult = std::vector<std::string>;

struct ResourceChoices final {
    bool use_technique;
    bool use_rct;
    bool use_domain;
    bool use_reinforcement;
    bool change_tools;
};

namespace AI {
    std::pair<bool, TurnResult> Fight(Character& c, CharacterContainer& bf);
    namespace Internal {
        ResourceChoices CheckResources(const Character& c, const Base::Brain& brain);
        TurnResult ApplyResources(const ResourceChoices& rc, Character& c);
    }
}