#pragma once
#include "Identity.hpp"
#include <cstdint>

enum class EffectType : std::uint8_t {
    None,
    Decrease,
    Increase,
    Debuff,
    Buff
};

enum class EffectForType : std::uint8_t {
    None,
    Health,
    Durability,
    Strength,
    CursedEnergy,
    Output
};

struct StatusEffect final {
    Identity identity;
    double effect_amount{1.0};
    int turn_amount{3};
    EffectType effect_type{EffectType::None};
    EffectForType effect_for_type{EffectForType::None};
};