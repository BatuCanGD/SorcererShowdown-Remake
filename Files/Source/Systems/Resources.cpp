#include "../../Header/Systems/Resources.hpp"
#include "../../Header/Components/Characters.hpp"


void ApplyMods(Base::Stat& stat, bool apply_to_max) {
    double additive = 0.0;
    double multiplicative = 1.0;

    for (const auto& modifier : stat.modifiers) {
        additive += modifier.additive;
        multiplicative *= modifier.multiplicative;
    }
    if (apply_to_max){
        stat.maximum = (stat.origin + additive) * multiplicative;
    }else{
        stat.current = (stat.origin + additive) * multiplicative; 
    }
}

void Resources::ApplyModifiers(Character &c) {
    auto& v = c.stats;

    ApplyMods(v.health, true);
    ApplyMods(v.durability, false);
    ApplyMods(v.strength, false);
}

void Resources::Tick(CharacterContainer &cc) {
    for (auto& c : cc){
        ApplyModifiers(*c);
        if (auto* cr = c->CanUseSorcery()) {

        }
    }
}