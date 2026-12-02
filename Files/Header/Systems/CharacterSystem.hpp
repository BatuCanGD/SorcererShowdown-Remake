#pragma once
#include "../Components/Characters.hpp"

namespace CharSys {
    inline void kill(Dummy& c){
        c.stats.health.current = std::numeric_limits<double>::lowest();
        c.stats.health.modifiers.push_back({.multiplicative = 0.0});
    }
    enum class ActionType : std::uint8_t { Increment, Decrement, Fill, Reset };
    inline void brainDamage(Character& c, ActionType at){
        switch(at){
            case ActionType::Increment:
                ++c.brain.damage;
                break;
            case ActionType::Decrement:
                --c.brain.damage;
                break;
            case ActionType::Fill:
                c.brain.damage = Base::Brain::Damage::Lobotomite;
                break;
            case ActionType::Reset:
                c.brain.damage = Base::Brain::Damage::None;
                break;
        }
        
    }
}