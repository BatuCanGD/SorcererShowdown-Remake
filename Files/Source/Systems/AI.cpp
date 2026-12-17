#include "../../Header/Components/AI.hpp"
#include "../../Header/Components/Characters.hpp"
#include "../../Header/Utilities/Random.hpp"

std::pair<bool, TurnResult> AI::Fight(Character &c, CharacterContainer &bf) {
    TurnResult results;

    for (const auto& ch : Internal::ApplyResources(AI::Internal::CheckResources(c, c.brain), c)) {
        results.push_back(ch);
    }

    return {true, results};
}

ResourceChoices AI::Internal::CheckResources(const Character &c, const Base::Brain& brain) {
    ResourceChoices rc{};

    switch(brain.settings.resource_policy){
        case Intelligence::ResourcePolicy::Adaptive:
            if (brain.memory.last_fought) {
                
            }
            rc.change_tools = c.equipment.main.has_value();
            break;
        case Intelligence::ResourcePolicy::Conservative:

            break;
        case Intelligence::ResourcePolicy::Imprudent:

            break;
        case Intelligence::ResourcePolicy::Overcautious:

            break;
        case Intelligence::ResourcePolicy::Wasteful:

            break;
    }

    return rc;
}

TurnResult AI::Internal::ApplyResources(const ResourceChoices &rc, Character &c) {
    TurnResult results;
    if (rc.change_tools){

    }
    if (rc.use_technique){

    }
    if (rc.use_domain){

    }
    if (rc.use_reinforcement){

    }
    if (rc.use_rct){

    }
    return results;
}