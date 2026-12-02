#pragma once
#include <cstdint>
#include <cmath>

namespace SorSys {
    namespace Enum {
        enum class Stat : std::uint8_t { Reinforcement, RCT };  
        enum class Conversion : std::uint8_t { Cost, Value };
    }

    namespace Internal {
        inline constexpr double six_eyes_mult = 0.05;
        inline constexpr double rct_exp = 70.0;
        inline constexpr double rct_mult = 0.60;
        inline constexpr double rein_exp = 110.0;
        inline constexpr double rein_mult = 0.80;

        struct Params final {
            double exp;
            double mult;
        };

        [[nodiscard]] inline constexpr Params getParams(Enum::Stat stat) noexcept {
            switch (stat){
                case Enum::Stat::RCT:             return {rct_exp, rct_mult};
                case Enum::Stat::Reinforcement:   return {rein_exp, rein_mult};
                default:                          return {};
            }
        }

        [[nodiscard]] inline double inverseCost(double cur, double exp, double mult) {
            double r = exp * std::log1p(cur / (mult * exp));
            for (int i = 0; i < 50; ++i) {
                const double exp_val = std::exp(r / exp);
                const double f = mult * r * exp_val - cur;
                const double df = mult * exp_val * (1.0 + r / exp);
                const double next = r - f / df;
                if (std::abs(next - r) < 1e-10) {
                    return next;
                }
                r = next;
            }
            return r;
        }
        [[nodiscard]] inline double getCost(double cur, double exp, double mult) {
            return cur * (mult * std::exp(cur / exp));
        }
    }

    
    [[nodiscard]] inline double get(Enum::Stat s, Enum::Conversion cnv, double cost) {
        if (cost <= 0.0) {
            return 0.0;
        }
        const auto params = Internal::getParams(s);
        if (params.exp <= 0.0 || params.mult <= 0.0){
            return 0.0;
        }
        switch(cnv){
            case Enum::Conversion::Cost:      return Internal::getCost(cost, params.exp, params.mult);
            case Enum::Conversion::Value:     return Internal::inverseCost(cost, params.exp, params.mult);
            default:                    return 0.0;
        }
    }
    [[nodiscard]] inline double applySixEyes(double v) {
        return v * Internal::six_eyes_mult;
    }
}