#pragma once
#include "../Intelligence.hpp"
#include "../StatusEffect.hpp"
#include "../CursedTool.hpp"
#include <vector>
#include <utility>

namespace Base {
    enum class Trait : std::uint8_t { PhysicallyGifted };

    struct Brain final {
        enum class Damage : std::uint8_t { None, Minor, Moderate, Severe, Extreme, Lobotomite };
        Intelligence::Memory memory;
        Intelligence::Settings settings;
        Damage damage{Damage::None};
    private:
        friend inline Damage& operator++(Damage& b){
            if (b != Damage::Lobotomite) b = static_cast<Damage>(std::to_underlying(b) + 1);
            return b;
        }
        friend inline Damage& operator--(Damage& b){
            if (b != Damage::None) b = static_cast<Damage>(std::to_underlying(b) - 1);
            return b;
        }
    };
    struct Stun final {
        std::uint8_t timer{3};
        bool enabled{false};
    };
    struct State final {
        std::vector<StatusEffect> status_effects;
        std::optional<Trait> trait{};
        Stun stun{};
    };
    struct Modifier final {
        double additive{};
        double multiplicative{1.0};
    };
    struct Stat {
        const double origin{1.0};
        double maximum{1.0};
        double current{1.0};
        std::vector<Modifier> modifiers;
    };
    struct Stats final {
        Stat health{};
        Stat strength{};
        Stat durability{};
    };
    struct Equipment final {
        std::optional<CursedTool> main;
        std::optional<CursedTool> offhand;
        std::optional<std::vector<CursedTool>> inventory;
    };
}