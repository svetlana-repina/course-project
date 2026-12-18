#pragma once
#include <string>
#include <array>
#include <cstddef>

enum class CharacterClass
{
    Warrior,
    Mage,
    Priest,
    Rogue
};

struct ClassBaseStats
{
    int strength;
    int maxStamina;
    int agility;
    int defense;
    int intelligence;
    double crit;
    double critChance;
};

inline constexpr std::array<ClassBaseStats, 4> CLASS_BASE_STATS{{
    { 10, 50,  5, 10,  3, 1.20, 15.0 },
    {  3, 10, 10,  5, 25, 2.00, 25.0 },
    {  3, 10, 10,  5, 15, 1.75, 15.0 },
    {  5, 65, 20,  5,  3, 1.50, 20.0 }
}};

[[nodiscard]] const ClassBaseStats& GetBaseStats(CharacterClass c);
[[nodiscard]] std::string ToString(CharacterClass c);