#include "../../Header/Systems/Battlefield.hpp"
#include "../../Header/Components/Characters.hpp"

#include <stdexcept>

void Battlefield::eraseDead(){
    std::erase_if(field, [](const auto& x){ 
        return x->stats.health.current <= 0.0;
    });
}

void Battlefield::handleDomainExpansions() {
    for (const auto& c : field){
        if (const auto& cr = c->CanUseSorcery()) {
            
        }
    }
}

std::unique_ptr<Character>* Battlefield::getEntity(size_t id) {
    if (field.empty()) {
        throw std::runtime_error(std::format("Runtime Error: field is empty, thus getEntity cannot find an entity!"));
    }
    size_t low = 0, high = field.size();
    while (low < high) {
        const size_t mid = low + (high - low) / 2;
        const auto& middle = field[mid];
        const auto& middleman = middle->identity.id;

        if (middleman == id) {
            return &field[mid];
        }else if (middleman < id) {
            low = mid + 1;
        }else {
            high = mid;
        }
    }

    throw std::runtime_error(std::format("Runtime Error: getEntity couldn't find Id #{} or it doesn't exist", id));
}