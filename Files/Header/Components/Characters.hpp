#pragma once 
#include "Vitals/Base.hpp"
#include "Vitals/Sorcery.hpp"
#include "Identity.hpp"

#include <vector>
#include <memory>
#include <string>

struct Character;

using CharacterContainer = std::vector<std::unique_ptr<Character>>;
using TurnResult = std::vector<std::string>;

struct CurseUser;

struct Character {
    Identity identity;
    Base::State state;
    Base::Stats stats;
    Base::Equipment equipment;
    Base::Brain brain;
public:
    virtual ~Character() = default;
    [[nodiscard]] TurnResult SimulateTurn(CharacterContainer& cc);
    [[nodiscard]] inline virtual std::pair<bool, TurnResult> SimulateCustomTurn() { return {}; }
    [[nodiscard]] inline virtual CurseUser* CanUseSorcery() { return nullptr; }
};

struct CurseUser : Character {
    enum class Type : std::uint8_t { Sorcerer, CursedSpirit };
public:
    Sorcery::Jujutsu jujutsu;
    Sorcery::CursedEnergy cursed_energy;
    Sorcery::Amplification amplification;
    Sorcery::ReverseCursedTechnique rct;
public:
    [[nodiscard]] inline CurseUser* CanUseSorcery() override { return this; }
};
struct Shikigami final : Character {
    std::optional<Sorcery::Shikigami::Adaptation> adaptation;
    Sorcery::Shikigami::SummonType summon;
    Sorcery::Shikigami::Behaviour behaviour;
    Sorcery::Shikigami::SupportType support;
};