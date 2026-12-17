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
    inline bool turn(Battlefield& bf, const UserChoice& p) {
        for (const auto& c : bf.field) {
            if (p.character == &*c) {

            }else{
                Queue::Add(c->SimulateTurn(bf.field));
            }
        }

        bf.handleDomainExpansions();
        bf.eraseDead();
        if (bf.field.size() <= 1){
            return false;
        }
        Resources::tick(bf.field);
        Queue::Flush();
        return true;
    }
    inline bool run() {
        Battlefield bf;
        while(turn(bf, {}));
        return end();
    }
}