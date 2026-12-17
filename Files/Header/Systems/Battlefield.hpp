#pragma once
#include <memory>
#include <vector>
struct Character;

using CharacterContainer = std::vector<std::unique_ptr<Character>>;

struct Battlefield final {
    CharacterContainer field;
    CharacterContainer queue;

    void handleDomainExpansions();
    void eraseDead();

    std::unique_ptr<Character>* getEntity(size_t id);
    size_t getFieldSize();
};