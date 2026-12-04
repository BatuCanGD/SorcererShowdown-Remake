#pragma once
#include "Components/Characters.hpp"
#include "Systems/Resources.hpp"
#include "Systems/Battlefield.hpp"
#include "Logger/Logger.hpp"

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
                Queue::Add(c->SimulateTurn(cc));
            }
        }

        Battlefield::handleDomainExpansions(cc);
        Battlefield::EraseDead(cc);
        if (cc.size() <= 1){
            return false;
        }
        Resources::tick(cc);
        Queue::Flush();
        return true;
    }
    inline bool run() {
        CharacterContainer cc;
        while(turn(cc, {}));
        return end();
    }
}