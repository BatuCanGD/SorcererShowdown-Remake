#include "../../Header/Systems/Battlefield.hpp"
#include "../../Header/Components/Characters.hpp"

void Battlefield::HandleTheDead(CharacterContainer& cc){
    std::erase_if(cc, [](const auto& x){ 
        return x->stats.health.current <= 0.0;
    });
}

void Battlefield::HandleDomainExpansions(CharacterContainer &cc) {
    for (const auto& c : cc){
        if (const auto& cr = c->CanUseSorcery()) {
            
        }
    }
}