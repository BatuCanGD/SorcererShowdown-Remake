#pragma once
#include "StatusEffect.hpp"
#include "Damage.hpp"
#include "Identity.hpp"

#include <vector>
#include <cstdint>
#include <optional>

namespace Innate {
    namespace Enums {
        enum class RequiredThreshold : std::uint8_t { None, HighHealth, MidHealth, LowHealth };
        enum class ChantTier : std::uint8_t { None, First, Second, Third, Fourth, Max };
        enum class AttackType : std::uint8_t { Singular, AreaOfEffect };
        enum class BarrierStatus : std::uint8_t { Disallowed, Inactive, Active};
    }        
    struct Requirements final {
        Enums::RequiredThreshold stat_req{Enums::RequiredThreshold::None};
        Enums::ChantTier chant_req{};
    }; 
    struct Ability final {
        Identity id{};
        std::optional<StatusEffect> given_effect;
        std::optional<Requirements> requirements;
        Damage damage{};
        double cost{1.0};
        double output_cost{1.0};
        Enums::ChantTier chant_tier{};
        Enums::AttackType attack_type{Enums::AttackType::Singular};
    };
    struct Barrier final {
        std::optional<double> barrier_strength{}; // how much reinforcement is needed to bypass ones barrier 
        Enums::BarrierStatus status{Enums::BarrierStatus::Disallowed};
    };
    struct Technique final {
        Identity identity;
        std::vector<Innate::Ability> abilities;
        Innate::Barrier barrier;
    };
}
