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
    { 10, 50,  5, 10,  5, 1.20, 6.0 },
    {  3, 10, 10,  5, 25, 2.00, 10.0 },
    {  3, 10, 10,  5, 15, 1.75, 8.0 },
    {  7, 65, 20,  7,  5, 1.50, 12.0 }
}};

[[nodiscard]] const ClassBaseStats& GetBaseStats(CharacterClass c);
[[nodiscard]] std::string ToString(CharacterClass c);