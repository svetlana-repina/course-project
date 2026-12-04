#include "character_class.hpp"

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