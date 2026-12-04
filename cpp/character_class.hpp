#pragma once
#include <string>

enum class CharacterClass
{
    Warrior,
    Mage,
    Priest,
    Rogue
};

[[nodiscard]] std::string ToString(CharacterClass c);