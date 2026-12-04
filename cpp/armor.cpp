#include "armor.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <utility>

Armor::Armor()
    : name("Роба"),
    defenseBonus(0),
    agilityPenalty(0),
    durability(100),
    maxDurability(100),
    allowedClasses{ CharacterClass::Warrior, 
                    CharacterClass::Mage,
                    CharacterClass::Priest, 
                    CharacterClass::Rogue }
{
    std::cout << "Создана броня по умолчанию: " << name << "\n";
}

Armor::Armor(std::string name, int defenseBonus, int agilityPenalty, 
        int maxDurability, std::vector<CharacterClass> allowedClasses)
    : name(std::move(name)),
    defenseBonus(defenseBonus),
    agilityPenalty(agilityPenalty),
    durability(maxDurability),
    maxDurability(maxDurability),
    allowedClasses(std::move(allowedClasses))
{
    if (this->name.empty())
    {
        throw std::invalid_argument("Название брони не может быть пустым");
    }
    if (defenseBonus < 0)
    {
        throw InvalidParameter("defenseBonus", defenseBonus);
    }
    if (agilityPenalty < 0)
    {
        throw InvalidParameter("agilityPenalty", agilityPenalty);
    }
    if (maxDurability <= 0 || maxDurability > 100)
    {
        throw InvalidParameter("maxDurability", maxDurability);
    }
    if (this->allowedClasses.empty())
    {
        throw std::invalid_argument("Список допустимых классов не может быть пустым");
    }
}

const std::string& Armor::GetName() const
{
    return name;
}

int Armor::GetDefenseBonus() const
{
    return defenseBonus;
}

int Armor::GetAgilityPenalty() const
{
    return agilityPenalty;
}

int Armor::GetDurability() const
{
    return durability;
}

int Armor::GetMaxDurability() const
{
    return maxDurability;
}

const std::vector<CharacterClass>& Armor::GetAllowedClasses() const
{
    return allowedClasses;
}

bool Armor::IsAllowedFor(CharacterClass c) const
{
    for (CharacterClass allowed : allowedClasses)
    {
        if (allowed == c)
        {
            return true;
        }
    }
    return false;
}

bool Armor::IsBroken() const
{
    return durability <= 0;
}

int Armor::ReduceDamage(int amount) const
{
    if (amount < 0)
    {
        return 0;
    }
    if (IsBroken())
    {
        return amount;
    }
    return amount > defenseBonus ? amount - defenseBonus : 0;
}

bool Armor::Use()
{
    if (durability <= 0)
    {
        return false;
    }
    --durability;
    return true;
}

bool Armor::operator==(const Armor& other) const
{
    return name == other.name && defenseBonus == other.defenseBonus;
}

std::strong_ordering Armor::operator<=>(const Armor& other) const
{
    if (auto cmp = name <=> other.name; cmp!=0)
    {
        return cmp;
    }
    return defenseBonus <=> other.defenseBonus;
}

std::ostream& operator<<(std::ostream& out, const Armor& armor)
{
    return out << "Броня " << armor.name 
             << "\nБонус защиты:     " << armor.defenseBonus
             << "\nШтраф к ловкости: " << armor.agilityPenalty
             << "\nПрочность:        " << armor.durability << "/" << armor.maxDurability;
}