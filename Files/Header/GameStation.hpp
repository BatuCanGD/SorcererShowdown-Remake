#pragma once
#include "Components/Characters.hpp"
#include "Systems/Resources.hpp"
#include "Systems/Battlefield.hpp"
#include <cstdint>
#include "Logger/Logger.hpp"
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
                for (const auto& s : c->DoTurn()){
                    Queue::Add(s);
                }
            }
        }

        Battlefield::handleDomainExpansions(cc);
        Battlefield::handleTheDead(cc);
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