#include "../../Header/Systems/Combat.hpp"
#include "../../Header/Components/Characters.hpp"

Results Combat::damage(double d, const Character& c) {
    bool can_hit{true};
    if (can_hit){
        d /= c.stats.durability.current;
    }
    return { d, can_hit };
}

Results Combat::attack(const Character &c1, const Character &c2) {
    double damage = c1.stats.strength.current;
    const auto res = Combat::damage(damage, c2);
    return res;
}