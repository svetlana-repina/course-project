#include "priest.hpp"
#include "battle_log.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <algorithm>

Priest::Priest(const std::string& name, int maxHealth, std::unique_ptr<Weapon> weapon, std::unique_ptr<Armor> armor, int maxMana)
    : BaseCharacter(name, maxHealth, 
    GetBaseStats(CharacterClass::Priest).strength,
    GetBaseStats(CharacterClass::Priest).maxStamina,
    GetBaseStats(CharacterClass::Priest).agility,
    GetBaseStats(CharacterClass::Priest).defense,
    GetBaseStats(CharacterClass::Priest).intelligence,
    GetBaseStats(CharacterClass::Priest).crit,
    GetBaseStats(CharacterClass::Priest).critChance, 
    std::move(weapon), 
    std::move(armor), 
    CharacterClass::Priest), 
    mana(maxMana),
    maxMana(maxMana)
{
    if (maxMana <= 0)
    {
        throw InvalidParameter("maxMana", maxMana);
    }
    std::cout << "Создан жрец: " << GetName() << "\n";
}

Priest::~Priest() noexcept
{
    std::cout << "Жрец уничтожен: " << GetName() << "\n";
}

int Priest::Attack(BaseCharacter& target)
{
    if (!IsAlive())
    {
        throw CharacterIsDead(GetName());
    }
    
    if (!target.IsAlive())
    {
        throw CharacterIsDead(target.GetName());
    }

    if (mana < manaAttackCost)
    {
        throw NotEnoughMana(GetName(), manaAttackCost, mana);
    }

    mana -= manaAttackCost;
    int intelligenceBonus = GetIntelligence() / 4;
    int baseDamage = GetWeapon()->CalculateBaseDamage(GetStrength()) + intelligenceBonus;
    int finalDamage = ApplyCrit(baseDamage);
    bool isCrit = (finalDamage > baseDamage);
    int dealtDamage = target.TakeDamage(finalDamage);
    BattleLog::LogAttack(*this, target, dealtDamage, isCrit);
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

    return dealtDamage;
}

std::unique_ptr<BaseCharacter> Priest::Clone() const
{
    return std::make_unique<Priest>(*this);
}

std::string Priest::Describe() const
{
    return GetName() + "\nЗдоровье:                " + std::to_string(GetHealth())
                     + "\nВыносливость:            " + std::to_string(GetStamina())
                     + "\nЛовкость:                " + std::to_string(GetAgility())
                     + "\nЗащита:                  " + std::to_string(GetDefense())
                     + "\nИнтеллект:               " + std::to_string(GetIntelligence())
                     + "\nКритический урон:       x" + std::to_string(GetTotalCrit())
                     + "\nШанс критического удара: " + std::to_string(GetTotalCritChance())
                     + "\nМана:                    " + std::to_string(mana) + "/" + std::to_string(maxMana) + "\n";
}

void Priest::UseSkill(BaseCharacter& target)
{
    if (!IsAlive())
    {
        throw CharacterIsDead(GetName());
    }

    if (mana < manaSkillCost)
    {
        throw NotEnoughMana(GetName(), manaSkillCost, mana);
    }

    mana -= manaSkillCost;
    int healAmount = GetIntelligence();
    std::cout << GetName() << " использует навык\n";
    Heal(healAmount);
    BattleLog::LogHeal(*this, healAmount);
}

void Priest::SkipTurn()
{
    mana = std::min(mana + manaAttackCost, maxMana);
    std::cout << GetName() << " пропускает ход и восстанавливает часть маны\n";
}

bool Priest::SpendMana(int amount)
{
    if (amount < 0 || mana < amount) return false;
    mana -= amount;
    return true;
}

void Priest::RestoreMana(int amount)
{
    if (amount > 0)
    {
        mana = std::min(mana + amount, maxMana);
    }
}

int Priest::GetMana() const
{
    return mana;
}

int Priest::GetMaxMana() const
{
    return maxMana;
}

CharacterClass Priest::GetClass() const
{
    return CharacterClass::Priest;
}