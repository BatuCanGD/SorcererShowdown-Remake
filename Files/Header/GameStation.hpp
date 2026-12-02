#pragma once
#include "Systems/Resources.hpp"
#include "Systems/Battlefield.hpp"
#include <cstdint>
class Character;

enum class Skip : std::uint8_t {
    None,
    Turns,
    Rounds
};
struct UserChoice {
    Character* character{nullptr};
    Skip skip{Skip::None};
};

namespace Game {
    inline bool end() {

        return false;
    }
    inline bool turn(CharacterContainer& cc, const UserChoice& p) {
        for (const auto& c : cc) {
            if (p.character == &*c) {

            }else{

            }
        }

        Battlefield::HandleDomainExpansions(cc);
        Battlefield::HandleTheDead(cc);
        if (cc.size() <= 1){
            return false;
        }
        Resources::Tick(cc);

        return true;
    }
    inline bool run() {
        CharacterContainer cc;
        while(turn(cc, {}));
        return end();
    }
}