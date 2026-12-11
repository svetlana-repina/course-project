#pragma once
#include "character_class.hpp"
#include <string>
#include <vector>
#include <iosfwd>

enum class DamageType
{
    Physical,
    Magical
};

class Weapon
{
    private:
        std::string name;
        int damage;
        DamageType damageType;
        int durability;
        int maxDurability;
        double bonusCrit;
        double bonusCritChance;
        std::vector<CharacterClass> allowedClasses;

    public:
        Weapon();
        Weapon(const std::string& name, int damage, DamageType damageType, 
            int maxDurability, double bonusCrit, double bonusCritChance, 
            std::vector<CharacterClass> allowedClasses = {
               CharacterClass::Warrior,
               CharacterClass::Mage,
               CharacterClass::Priest,
               CharacterClass::Rogue
            });
        ~Weapon() noexcept;

        [[nodiscard]] std::string GetName() const;
        [[nodiscard]] int GetDamage() const;
        [[nodiscard]] DamageType GetDamageType() const;
        [[nodiscard]] int GetDurability() const;
        [[nodiscard]] double GetBonusCrit() const;
        [[nodiscard]] double GetBonusCritChance() const;
        [[nodiscard]] const std::vector<CharacterClass>& GetAllowedClasses() const;
        [[nodiscard]] std::string DamageTypeToString() const;
        [[nodiscard]] int CalculateBaseDamage(int strength) const;
        bool Use();
        [[nodiscard]] bool IsBroken() const;
        [[nodiscard]] bool IsAllowedFor(CharacterClass c) const;

        bool operator==(const Weapon& other) const;
        
        friend std::ostream& operator<<(std::ostream& out, const Weapon& weapon);
};