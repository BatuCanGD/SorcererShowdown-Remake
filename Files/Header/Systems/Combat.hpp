#pragma once
struct Character;

struct Results final {
    double damage{};
    bool did_hit{};
};

namespace Combat {
    Results damage(double d, const Character& c1);
    Results attack(const Character& c1, const Character& c2);
}