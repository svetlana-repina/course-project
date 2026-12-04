#pragma once
#include "character_class.hpp"
#include <compare>
#include <iosfwd>
#include <string>
#include <vector>

class Armor
{
private:
    std::string name;
    int defenseBonus;
    int agilityPenalty;
    int durability;
    int maxDurability;
    std::vector<CharacterClass> allowedClasses;

public:
    Armor();
    Armor(std::string name, int defenseBonus, int agilityPenalty, 
        int maxDurability, std::vector<CharacterClass> allowedClasses);
    [[nodiscard]] const std::string& GetName() const;
    [[nodiscard]] int GetDefenseBonus() const;
    [[nodiscard]] int GetAgilityPenalty() const;
    [[nodiscard]] int GetDurability() const;
    [[nodiscard]] int GetMaxDurability() const;
    [[nodiscard]] const std::vector<CharacterClass>& GetAllowedClasses() const;

    [[nodiscard]] bool IsAllowedFor(CharacterClass c) const;
    [[nodiscard]] bool IsBroken() const;
    [[nodiscard]] int ReduceDamage(int amount) const;
    bool Use();
    
    bool operator==(const Armor& other) const;
    std::strong_ordering operator<=>(const Armor& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Armor& armor);
};