#include "weapon.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <utility>

Weapon::Weapon()
    : name("Кулак"), 
    damage(1), 
    damageType(DamageType::Physical), 
    durability(100), 
    maxDurability(100), 
    bonusCrit(0.0), 
    bonusCritChance(0.0),
    allowedClasses{ CharacterClass::Warrior, 
                    CharacterClass::Mage,
                    CharacterClass::Priest, 
                    CharacterClass::Rogue }
{
    std::cout << "Создано оружие по умолчанию: " << name << "\n";
}

Weapon::Weapon(const std::string& name, int damage, DamageType damageType, int maxDurability, 
    double bonusCrit, double bonusCritChance, std::vector<CharacterClass> allowedClasses)
    : name(name), 
    damage(damage), 
    damageType(damageType), 
    durability(maxDurability), 
    maxDurability(maxDurability), 
    bonusCrit(bonusCrit), 
    bonusCritChance(bonusCritChance),
    allowedClasses(std::move(allowedClasses))
{
    if (damage <= 0)
    {
        throw InvalidParameter("damage", damage);
    }
    if (maxDurability <= 0 || maxDurability > 100)
    {
        throw InvalidParameter("maxDurability", maxDurability);
    }
    if (bonusCrit < 0.0)
    {
        throw InvalidParameter("bonusCrit", bonusCrit);
    }
    if (bonusCritChance < 0.0)
    {
        throw InvalidParameter("bonusCritChance", bonusCritChance);
    }
    if (this->allowedClasses.empty())
    {
        throw std::invalid_argument("Список допустимых классов не может быть пустым");
    }
    std::cout << "Создано оружие: " << name << "\n";
}

Weapon::~Weapon() noexcept
{
    std::cout << "Оружие уничтожено: " << name << "\n";
}

std::string Weapon::GetName() const 
{
    return name;
}

int Weapon::GetDamage() const 
{
    return damage;
}

DamageType Weapon::GetDamageType() const 
{
    return damageType;
}

int Weapon::GetDurability() const 
{
    return durability;
}

double Weapon::GetBonusCrit() const 
{
    return bonusCrit;
}

double Weapon::GetBonusCritChance() const 
{
    return bonusCritChance;
}

const std::vector<CharacterClass>& Weapon::GetAllowedClasses() const
{
    return allowedClasses;
}

std::string Weapon::DamageTypeToString() const
{
    switch(damageType)
    {
        case DamageType::Physical: return "физический";
        case DamageType::Magical: return "магический";
    }
    return "неизвестный";
}

int Weapon::CalculateBaseDamage(int strength) const 
{
    if (IsBroken()) 
    {
        return 1;
    }
    return damage + strength;
}

bool Weapon::Use()
{
    if (durability > 0) 
    {
        durability--;
        return true;
    }
    else 
    {
        std::cout << "Ваше оружие сломано!\n";
        return false;
    }
}

bool Weapon::IsBroken() const
{
    return durability <= 0;
}

bool Weapon::IsAllowedFor(CharacterClass c) const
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

bool Weapon::operator==(const Weapon& other) const
{
    return name == other.name && damageType == other.damageType;
}
        
std::ostream& operator<<(std::ostream& out, const Weapon& weapon)
{
    return out << "Оружие " << weapon.name << "\n"
               << "Урон:               " << weapon.damage << "\n" 
               << "Тип урона:          " << weapon.DamageTypeToString() << "\n"
               << "Прочность:          " << weapon.durability << " из " << weapon.maxDurability << "\n" 
               << "Бонус к крит урону: " << weapon.bonusCrit << "\n"
               << "Бонус к крит шансу: " << weapon.bonusCritChance << "\n";
}