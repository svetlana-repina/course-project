#pragma once
#include "base_character.hpp"
#include <vector>
#include <string>
#include <map>
#include <variant>

struct AttackEvent
{
    std::string attacker;
    std::string target;
    int damage;
    bool isCrit;
};

struct HealEvent
{
    std::string healer;
    int amount;
};

struct StatusEvent
{
    std::string message;
};

using LogEntry = std::variant<AttackEvent, HealEvent, StatusEvent>;

class BattleLog
{
private:
    static std::string title;
    static std::vector<LogEntry> entries;
    static std::map<std::string, int> totalDamageByFighter;

public:
    static void SetTitle(const std::string& title);
    static void Log(const std::string& message);
    static void LogAttack(BaseCharacter& attacker, BaseCharacter& target, int damage, bool isCrit);
    static void LogHeal(const BaseCharacter& healer, int amount);
    static void LogResult(BaseCharacter* winner);
    static int GetEntryCount();
    static void PrintBattleLog();
    static bool SaveToFile(const std::string& filename);
};