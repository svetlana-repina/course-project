using System;
using System.Collections.Generic;
using System.IO;

namespace RpgBattleSystem
{
    public abstract record LogEntry;
    public record AttackEvent(string Attacker, string Target, int Damage, bool IsCrit) : LogEntry;
    public record HealEvent(string Healer, int Amount) : LogEntry;
    public record StatusEvent(string Message) : LogEntry;

    public class BattleLog : IDisposable
    {
        public static string _title = "Бой";
        private static List<LogEntry> _entries = new List<LogEntry>();
        private static SortedDictionary<string, int> _totalDamageByFighter = new SortedDictionary<string, int>();
        private static bool _disposed;

        public  BattleLog(string title)
        {
            _title = title;
            _entries = new List<LogEntry>();
            _totalDamageByFighter = new SortedDictionary<string, int>();
            _disposed = false;
            Console.WriteLine($"Журнал {_title} открыт");
        }

        public static void SetTitle(string title)
        {
            _title = title;
            _entries.Clear();
            _totalDamageByFighter.Clear();
            _disposed = false;
        }

        public static void Log(string message)
        {
            if (_disposed)
            {
                Console.WriteLine("Журнал закрыт, невозможно добавить запись");
                return;
            }

            _entries.Add(new StatusEvent(message));
        }

        public static void LogAttack(BaseCharacter attacker, BaseCharacter target, int damage = 0, bool isCrit = false)
        {
            if (_disposed)
            {
                return;
            }

            _entries.Add(new AttackEvent(attacker.Name, target.Name, damage, isCrit));
            if (_totalDamageByFighter.ContainsKey(attacker.Name))
            {
                _totalDamageByFighter[attacker.Name] += damage;
            }
            else
            {
                _totalDamageByFighter[attacker.Name] = damage;
            }
        }

        public static void LogHeal(BaseCharacter healer, int amount)
        {
            if (_disposed)
            {
                return;
            }

            _entries.Add(new HealEvent(healer.Name, amount));
        }

        public static void LogResult(BaseCharacter? winner)
        {
            if (winner != null)
            {
                _entries.Add(new StatusEvent($"Победитель: {winner.Name}"));
            }
            else
            {
                _entries.Add(new StatusEvent("Ничья"));
            }
        }

        public static int GetEntryCount()
        {
            return _entries.Count;
        }

        public static void PrintBattleLog()
        {
            Console.WriteLine($"\n========== ЖУРНАЛ БОЯ {_title} ==========");
            foreach (LogEntry entry in _entries)
            {
                string line = entry switch
                {
                    AttackEvent e => $"[Атака] {e.Attacker} -> {e.Target}: {e.Damage} урона{(e.IsCrit ? " (КРИТ!)" : "")}",
                    HealEvent e   => $"[Лечение] {e.Healer} восстановил {e.Amount} HP",
                    StatusEvent e => $"[Событие] {e.Message}",
                    _             => throw new ArgumentOutOfRangeException(nameof(entry))
                };
                Console.WriteLine($" {line}");
            }

            if (_totalDamageByFighter.Count > 0)
            {
                Console.WriteLine("--- Статистика урона: ---");
                foreach (var (name, dmg) in _totalDamageByFighter)
                {
                    Console.WriteLine($"  {name}: {dmg}");
                }
            }
            Console.WriteLine("========================================");
        }

        public void Dispose()
        {
            if (_disposed)
            {
                return;
            }
            Console.WriteLine($"Журнал {_title} закрыт.\nЗаписей: {_entries.Count}");
            _disposed = true;
        }

        public static bool SaveToFile(string filename)
        {
            try
            {
                using var writer = new StreamWriter(filename);
                writer.WriteLine($"========== ЖУРНАЛ БОЯ: {_title} ==========");
                foreach (LogEntry entry in _entries)
                {
                    string line = entry switch
                    {
                        AttackEvent e => $"[Атака] {e.Attacker} -> {e.Target}: {e.Damage} урона{(e.IsCrit ? " (КРИТ!)" : "")}",
                        HealEvent e   => $"[Лечение] {e.Healer} восстановил {e.Amount} HP",
                        StatusEvent e => $"[Событие] {e.Message}",
                        _             => throw new ArgumentOutOfRangeException(nameof(entry))
                    };
                    writer.WriteLine(line);
                }

                if (_totalDamageByFighter.Count > 0)
                {
                    writer.WriteLine("--- Статистика урона: ---");
                    foreach (var (name, dmg) in _totalDamageByFighter)
                    {
                        writer.WriteLine($"  {name}: {dmg}");
                    }
                }
                writer.WriteLine("========================================");
                return true;
            }
            catch
            {
                return false;
            }
        }
    }
}