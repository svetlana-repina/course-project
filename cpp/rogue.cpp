#include "rogue.hpp"
#include "battle_log.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <algorithm>

Rogue::Rogue(const std::string& name, int maxHealth, std::unique_ptr<Weapon> weapon, std::unique_ptr<Armor> armor, int poisonDamage)
    : BaseCharacter(name, maxHealth, 
    GetBaseStats(CharacterClass::Rogue).strength,
    GetBaseStats(CharacterClass::Rogue).maxStamina,
    GetBaseStats(CharacterClass::Rogue).agility,
    GetBaseStats(CharacterClass::Rogue).defense,
    GetBaseStats(CharacterClass::Rogue).intelligence,
    GetBaseStats(CharacterClass::Rogue).crit,
    GetBaseStats(CharacterClass::Rogue).critChance, 
    std::move(weapon), 
    std::move(armor), 
    CharacterClass::Rogue),
    poisonDamage(poisonDamage)
{
    if (poisonDamage < 0)
    {
        throw InvalidParameter("poisonDamage", poisonDamage);
    }
    std::cout << "Создан разбойник: " << GetName() << "\n";
}

Rogue::~Rogue() noexcept
{
    std::cout << "Разбойник уничтожен: " << GetName() << "\n";
}

int Rogue::Attack(BaseCharacter& target)
{
    if (!IsAlive())
    {
        throw CharacterIsDead(GetName());
    }

    if (!target.IsAlive())
    {
        throw CharacterIsDead(target.GetName());
    }

    int totalDealtDamage = 0;

    for (int i = 0; i < 2; i++)
    {
        if (!SpendStamina(staminaAttackCost))
        {
            throw NotEnoughStamina(GetName(), staminaAttackCost, GetStamina());
        }

        int baseDamage = GetWeapon()->CalculateBaseDamage(GetStrength());
        int finalDamage = ApplyCrit(baseDamage);
        bool isCrit = (finalDamage > baseDamage);
        int dealtDamage = target.TakeDamage(finalDamage);
        BattleLog::LogAttack(*this, target, dealtDamage, isCrit);
        totalDealtDamage += dealtDamage;
        GetWeapon()->Use();

        std::cout << GetName() << " атакует " << target.GetName();
        if (isCrit)
        {
            std::cout << " и наносит критический удар(x" << GetTotalCrit() << ") " << dealtDamage << "\n";
        } 
        else
        {
            std::cout << " и наносит " << dealtDamage << " урона.\n";
        }
    }

    return totalDealtDamage;
}

std::unique_ptr<BaseCharacter> Rogue::Clone() const
{
    return std::make_unique<Rogue>(*this);
}

std::string Rogue::Describe() const
{
    return GetName() + "\nЗдоровье:                " + std::to_string(GetHealth())
                     + "\nВыносливость:            " + std::to_string(GetStamina())
                     + "\nЛовкость:                " + std::to_string(GetAgility())
                     + "\nЗащита:                  " + std::to_string(GetDefense())
                     + "\nИнтеллект:               " + std::to_string(GetIntelligence())
                     + "\nКритический урон:       x" + std::to_string(GetTotalCrit())
                     + "\nШанс критического удара: " + std::to_string(GetTotalCritChance()) + "\n";
}
    
void Rogue::UseSkill(BaseCharacter& target)
{
    if (!IsAlive())
    {
        throw CharacterIsDead(GetName());
    }

    if (!target.IsAlive())
    {
        throw CharacterIsDead(target.GetName());
    }

    if (!SpendStamina(staminaSkillCost))
    {
        throw NotEnoughStamina(GetName(), staminaSkillCost, GetStamina());
    }

    for (int i = 0; i < 2; i++)
    {
        int baseDamage = GetWeapon()->CalculateBaseDamage(GetStrength());
        int skillDamage = ApplyCrit(baseDamage) + poisonDamage;
        bool isCrit = (skillDamage > baseDamage + poisonDamage);
        int dealtDamage = target.TakeDamage(skillDamage);
        BattleLog::LogAttack(*this, target, dealtDamage, isCrit);
        GetWeapon()->Use();
        std::cout << GetName() << " использует навык и наносит удар ядовитым оружием " << target.GetName() << " и наносит " << dealtDamage;
        if (isCrit)
        {
            std::cout << " (КРИТ)";
        }
        std::cout << "\n";
    }
}

void Rogue::SkipTurn()
{
    RestoreStamina(staminaAttackCost);
    std::cout << GetName() << " пропускает ход и восстанавливает часть энергии\n";
}

int Rogue::GetPoisonDamage() const
{
    return poisonDamage;
}

CharacterClass Rogue::GetClass() const
{
    return CharacterClass::Rogue;
}