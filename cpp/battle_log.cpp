#include "battle_log.hpp"
#include <iostream>
#include <variant>
#include <fstream>

namespace
{
    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };
}

std::string BattleLog::title = "Бой";
std::vector<LogEntry> BattleLog::entries;
std::map<std::string, int> BattleLog::totalDamageByFighter;

void BattleLog::SetTitle(const std::string& title)
{
    BattleLog::title = title;
    entries.clear();
    totalDamageByFighter.clear();
}

void BattleLog::Log(const std::string& message)
{
    entries.emplace_back(StatusEvent{ message });
}

void BattleLog::LogAttack(BaseCharacter& attacker, BaseCharacter& target, int damage, bool isCrit)
{
    entries.emplace_back(AttackEvent{ attacker.GetName(), target.GetName(), damage, isCrit });
    totalDamageByFighter[attacker.GetName()] += damage;
}

void BattleLog::LogHeal(const BaseCharacter& healer, int amount)
{
    entries.emplace_back(HealEvent{ healer.GetName(), amount });
}

void BattleLog::LogResult(BaseCharacter* winner)
{
    if (winner)
    {
        entries.emplace_back(StatusEvent{ "Победитель: " + winner->GetName() });
    }
    else
    {
        entries.emplace_back(StatusEvent{ "Ничья" });
    }
}

int BattleLog::GetEntryCount()
{
    return static_cast<int>(entries.size());
}

void BattleLog::PrintBattleLog()
{
    std::cout << "\n========== ЖУРНАЛ БОЯ " << title << " ==========\n";
    for (const auto& entry : entries)
    {
        std::visit(Overloaded{
            [](const AttackEvent& e)
            {
                std::cout << "[Атака] " << e.attacker << " -> " << e.target
                          << ": " << e.damage << " урона"
                          << (e.isCrit ? " (КРИТ!)" : "") << "\n";
            },
            [](const HealEvent& e)
            {
                std::cout << "[Лечение] " << e.healer << " восстановил " << e.amount << " HP\n";
            },
            [](const StatusEvent& e)
            {
                std::cout << "[Событие] " << e.message << "\n";
            }
        }, entry);
    }

    if (!totalDamageByFighter.empty())
    {
        std::cout << "--- Статистика урона: ---\n";
        for (const auto& [name, dmg] : totalDamageByFighter)
        {
            std::cout << "  " << name << ": " << dmg << "\n";
        }
    }
    std::cout << "========================================\n";
}

bool BattleLog::SaveToFile(const std::string& filename)
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        return false;
    }

    out << "========== ЖУРНАЛ БОЯ: " << title << " ==========\n";
    for (const auto& entry : entries)
    {
        std::visit(Overloaded{
            [&out](const AttackEvent& e)
            {
                out << "[Атака] " << e.attacker << " -> " << e.target
                    << ": " << e.damage << " урона"
                    << (e.isCrit ? " (КРИТ!)" : "") << "\n";
            },
            [&out](const HealEvent& e)
            {
                out << "[Лечение] " << e.healer << " восстановил " << e.amount << " HP\n";
            },
            [&out](const StatusEvent& e)
            {
                out << "[Событие] " << e.message << "\n";
            }
        }, entry);
    }

    if (!totalDamageByFighter.empty())
    {
        out << "--- Статистика урона: ---\n";
        for (const auto& [name, dmg] : totalDamageByFighter)
        {
            out << "  " << name << ": " << dmg << "\n";
        }
    }
    out << "========================================\n";
    return true;
}