#include "../../Header/Systems/Combat.hpp"
#include "../../Header/Components/Characters.hpp"

Results Combat::Damage(double d, const Character& c) {
    bool can_hit{true};
    if (can_hit){
        d /= c.stats.durability.current;
    }
    return { d, can_hit };
}

Results Combat::Attack(const Character &c1, const Character &c2) {
    double damage = c1.stats.strength.current;
    const auto res = Combat::Damage(damage, c2);
    return res;
}