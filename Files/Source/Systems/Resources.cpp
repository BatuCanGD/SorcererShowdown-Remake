#include "../../Header/Systems/Resources.hpp"
#include "../../Header/Components/Characters.hpp"


void ApplyMods(Base::Stat& stat, double& modified_stat) {
    double additive = 0.0;
    double multiplicative = 1.0;

    for (const auto& modifier : stat.modifiers) {
        additive += modifier.additive;
        multiplicative *= modifier.multiplicative;
    }
    modified_stat = (stat.origin + additive) * multiplicative;
}

void Resources::ApplyModifiers(Character &c) {
    auto& v = c.stats;

    ApplyMods(v.health, v.health.maximum);
    ApplyMods(v.durability, v.durability.current);
    ApplyMods(v.strength, v.strength.current);
}

void Resources::Tick(CharacterContainer &cc) {
    for (auto& c : cc){
        ApplyModifiers(*c);
        if (auto* cr = c->CanUseSorcery()) {

        }
    }
}