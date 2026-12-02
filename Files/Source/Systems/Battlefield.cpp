#include "../../Header/Systems/Battlefield.hpp"
#include "../../Header/Components/Characters.hpp"

void Battlefield::handleTheDead(CharacterContainer& cc){
    std::erase_if(cc, [](const auto& x){ 
        return x->stats.health.current <= 0.0;
    });
}

void Battlefield::handleDomainExpansions(CharacterContainer &cc) {
    for (const auto& c : cc){
        if (const auto& cr = c->CanUseSorcery()) {
            
        }
    }
}