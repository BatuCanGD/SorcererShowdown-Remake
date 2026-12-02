#pragma once
#include <memory>
#include <vector>
struct Character;

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

namespace Battlefield {
    void handleDomainExpansions(CharacterContainer& cc);
    void handleTheDead(CharacterContainer& cc);
}