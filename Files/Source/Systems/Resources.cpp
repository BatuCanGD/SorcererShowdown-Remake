#include "../../Header/Systems/Resources.hpp"
#include "../../Header/Components/Characters.hpp"


void Resources::ApplyStat(Base::Stat& stat, double& modified_stat) {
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

    ApplyStat(v.health, v.health.maximum);
    ApplyStat(v.durability, v.durability.current);
    ApplyStat(v.strength, v.strength.current);
    if (auto* cr = c.CanUseSorcery()){
        ApplyStat(cr->cursed_energy, cr->cursed_energy.maximum);
    }
}

void Resources::Tick(CharacterContainer &cc) {
    for (auto& c : cc){
        ApplyModifiers(*c);
        if (auto* cr = c->CanUseSorcery()) {

        }
    }
}