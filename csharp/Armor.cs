using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public class Armor : IEquatable<Armor>, IComparable<Armor>
    {
        public string Name { get; }
        public int DefenseBonus { get; }
        public int AgilityPenalty { get; }
        public int Durability { get; internal set; }
        public int MaxDurability { get; }
        public IReadOnlyList<CharacterClass> AllowedClasses { get; }

        public Armor() : this("Роба", 0, 0, 100,
            new[] { CharacterClass.Warrior, CharacterClass.Mage,
                    CharacterClass.Priest,  CharacterClass.Rogue })
        {}

        public Armor(string name, int defenseBonus, int agilityPenalty,
                     int maxDurability, IEnumerable<CharacterClass> allowedClasses)
        {
            if (string.IsNullOrWhiteSpace(name))
            {
                throw new ArgumentException("Название брони не может быть пустым");
            }
            if (defenseBonus < 0)
            {
                throw new InvalidCharacterParameter("defenseBonus", defenseBonus);
            }
            if (agilityPenalty < 0)
            {
                throw new InvalidCharacterParameter("agilityPenalty", agilityPenalty);
            }
            if (maxDurability <= 0 || maxDurability > 100)
            {
                throw new InvalidCharacterParameter("maxDurability", maxDurability);
            }
            Name = name;
            DefenseBonus = defenseBonus;
            AgilityPenalty = agilityPenalty;
            Durability = maxDurability;
            MaxDurability = maxDurability;

            var list = allowedClasses.ToList();
            if (list.Count == 0)
            {
                throw new ArgumentException("Список допустимых классов не может быть пустым");
            }
            AllowedClasses = list;
        }

        public Armor(Armor other)
        {
            Name = other.Name;
            DefenseBonus = other.DefenseBonus;
            AgilityPenalty = other.AgilityPenalty;
            Durability = other.Durability;
            MaxDurability = other.MaxDurability;
            AllowedClasses = other.AllowedClasses.ToList();
        }

        public bool IsAllowedFor(CharacterClass c) => AllowedClasses.Contains(c);
        public bool IsBroken() => Durability <= 0;

        public int ReduceDamage(int amount)
        {
            if (amount < 0) return 0;
            if (IsBroken()) return amount;
            return amount > DefenseBonus ? amount - DefenseBonus : 0;
        }

        public bool Use()
        {
            if (Durability <= 0)
            {
                return false;
            }
            Durability--;
            return true;
        }

        public static bool operator ==(Armor? left, Armor? right)
        {
            if (ReferenceEquals(left, right))
            {
                return true;
            }
            if (left is null || right is null)
            {
                return false;
            }
            return left.Equals(right);
        }

        public static bool operator !=(Armor? left, Armor? right) => !(left == right);

        public bool Equals(Armor? other)
        {
            if (other is null) 
            {
                return false;
            }
            return Name == other.Name && DefenseBonus == other.DefenseBonus;
        }

        public override bool Equals(object? obj) => Equals(obj as Armor);
        public override int GetHashCode() => HashCode.Combine(Name, DefenseBonus);
        
        public int CompareTo(Armor? other)
        {
            if (other is null)
            {
                return 1;
            }
            int cmp = string.Compare(Name, other.Name, StringComparison.CurrentCulture);
            return cmp != 0 ? cmp : DefenseBonus.CompareTo(other.DefenseBonus);
        }

        public override string ToString() =>
            $"Броня: {Name}" + 
            $"\nБонус защиты:     {DefenseBonus}" +
            $"\nШтраф к ловкости: {AgilityPenalty}" +
            $"\nПрочность:        {Durability}/{MaxDurability}";
    }
}