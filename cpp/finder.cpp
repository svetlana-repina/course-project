#include "finder.hpp"
#include <algorithm>
#include <iostream>
#include <ranges>

const BaseCharacter* Find(const Fighters& fighter, std::string_view name)
{
    auto it = std::ranges::find_if(fighter, [name](const auto& c)
    {
        return c && c->GetName() == name;
    });
    return it != fighter.end() ? it->get() : nullptr;
}

const BaseCharacter* Find(const Fighters& fighter, std::size_t index)
{
    return index < fighter.size() ? fighter[index].get() : nullptr;
}

void PrintWeaponsForClass(std::span<const Weapon> arsenal, CharacterClass heroClass)
{
    std::cout << "Оружие для класса (" << ToString(heroClass) << "):\n";
    for (const auto& weapon : arsenal | std::views::filter([heroClass](const Weapon& w)
    {
        return w.IsAllowedFor(heroClass);
    }))
    {
        std::cout << "  - " << weapon.GetName() << " (урон: " << weapon.GetDamage() << ")\n";
    }
}