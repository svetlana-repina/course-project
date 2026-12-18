#include "character_class.hpp"

const ClassBaseStats& GetBaseStats(CharacterClass c)
{
    return CLASS_BASE_STATS[static_cast<std::size_t>(c)];
}

std::string ToString(CharacterClass c)
{
    switch(c)
    {
        case CharacterClass::Warrior: return "воин";
        case CharacterClass::Mage: return "маг";
        case CharacterClass::Priest: return "жрец";
        case CharacterClass::Rogue: return "разбойник";
        default: return "?";
    }
}