#include "../Header/Components/Characters.hpp"
#include "../Header/Components/AI.hpp"
#include <format>

TurnResult Character::SimulateTurn(CharacterContainer& cc) {
    if (state.stun.enabled){
        return {std::format("{}'s Turn was skipped due to being stunned!", GetInfo::Name(identity))};
    }
    if (const auto& [success, logs] = SimulateCustomTurn(); success){
        return logs;
    }
    if (const auto& [success, logs] = AI::Fight(*this, cc); success) {
        return logs;
    }
    return {"End of simulate turn was reached"};
}