#include "../../Header/Systems/Resources.hpp"
#include "../../Header/Components/Characters.hpp"


void Resources::applyStat(Base::Stat& stat, double& modified_stat) {
    double additive = 0.0;
    double multiplicative = 1.0;

    for (const auto& modifier : stat.modifiers) {
        additive += modifier.additive;
        multiplicative *= modifier.multiplicative;
    }
    modified_stat = (stat.origin + additive) * multiplicative;
}

void Resources::applyModifiers(Character &c) {
    auto& v = c.stats;
    applyStat(v.health, v.health.maximum);
    applyStat(v.durability, v.durability.current);
    applyStat(v.strength, v.strength.current);
    if (auto* cr = c.CanUseSorcery()){
        applyStat(cr->cursed_energy, cr->cursed_energy.maximum);
        applyStat(cr->cursed_energy.output, cr->cursed_energy.output.maximum);
    }
}

void Resources::tick(CharacterContainer &cc) {
    for (auto& c : cc){
        applyModifiers(*c);
        if (auto* cr = c->CanUseSorcery()) {

        }
    }
}