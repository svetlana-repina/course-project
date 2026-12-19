using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public static class Finder
    {
        public static BaseCharacter? Find(IReadOnlyList<BaseCharacter> fighters, string name) => fighters.FirstOrDefault(c => c.Name == name);

        public static BaseCharacter? Find(IReadOnlyList<BaseCharacter> fighters, int index) => index >= 0 && index < fighters.Count ? fighters[index] : null;

        public static void PrintWeaponsForClass(ReadOnlySpan<Weapon> arsenal, CharacterClass heroClass)
        {
            Console.WriteLine($"Оружие для класса ({heroClass.ClassToString()}):");
            foreach (Weapon weapon in arsenal)
            {
                if (weapon.IsAllowedFor(heroClass))
                {
                    Console.WriteLine($"  - {weapon.Name} (урон: {weapon.Damage})");
                }
            }
        }
    }
}