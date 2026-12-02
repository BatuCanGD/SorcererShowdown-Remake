#include "../../Header/Logger/Presets.hpp"
#include "../../Header/Logger/Logger.hpp"
#include "../../Header/Components/Characters.hpp"

#include <vector>
#include <string>

void Presets::present::character(const Character &c) {
    Log::Line("HP:[{}/{}]", c.stats.health.current, c.stats.health.maximum);
    Log::Line("DR:[{}] | ST:[{}]", c.stats.durability.current, c.stats.strength.current);
}
void Presets::log::death(const CharacterContainer cc){
    std::vector<std::string> death_messages;
    for (const auto& c : cc){
        const double hp = c->stats.health.current;
        if (hp > 0.0) continue;
        std::string msg{""}, severity{"DEATH"}, color{"\x1b[38;5;237m"};
        
        if (hp <= -500.0){
            severity = "EXTREME";
            color = "\x1b[38;5;124m";
        }else if (hp <= -250.0){
            severity = "BRUTAL";
            color = "\x1b[38;5;160m";
        }else if (hp <= -100.0){
            severity = "OVERKILL";
            color = "\x1b[38;5;9m";
        }

        msg.append(std::format("[{0}{1}\x1b[0m] ({0}{2:.1f}\x1b[0m)", color, severity, hp));
        msg.append(std::format(" {} has been killed", GetInfo::Name(c->identity)));
        death_messages.push_back(msg);
    }
    if (death_messages.empty()){
        Log::Line("No characters have been defeated this turn");
        return;
    }
    for (const auto& m : death_messages) {
        Log::Line("{}", m);
    }
    if (death_messages.size() == cc.size()) {
        Log::Line("Everyone has been defeated!");
    }
}