using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public class Weapon : IEquatable<Weapon>, IComparable<Weapon>
    {
        public string Name { get; }
        public int Damage { get; }
        public DamageType DamageType { get; }
        public int Durability { get; internal set; }
        public int MaxDurability { get; }
        public double BonusCrit { get; }
        public double BonusCritChance { get; }
        public IReadOnlyList<CharacterClass> AllowedClasses { get; }

        public Weapon()
            : this("Кулак", 1, DamageType.Physical, 100, 0.0, 0.0)
        {
            Console.WriteLine($"Создано оружие по умолчанию: {Name}");
        }

        public Weapon(string name, int damage, DamageType damageType, int maxDurability, 
        double bonusCrit, double bonusCritChance, IEnumerable<CharacterClass>? allowedClasses = null)
        {
            Name = name;
            DamageType = damageType;
            if (damage <= 0)
            {
                throw new InvalidCharacterParameter("damage", damage);
            }
            Damage = damage;
            if (maxDurability <= 0 || maxDurability > 100)
            {
                throw new InvalidCharacterParameter("maxDurability", maxDurability);
            }
            MaxDurability = maxDurability;
            Durability = maxDurability;
            if (bonusCrit < 0.0)
            {
                throw new InvalidCharacterParameter("bonusCrit", bonusCrit);
            }
            BonusCrit = bonusCrit;
            if (bonusCritChance < 0.0)
            {
                throw new InvalidCharacterParameter("bonusCritChance", bonusCritChance);
            }
            BonusCritChance = bonusCritChance;
            var list = allowedClasses?.ToList() ?? new List<CharacterClass>
            {
                CharacterClass.Warrior, CharacterClass.Mage,
                CharacterClass.Priest,  CharacterClass.Rogue
            };
            if (list.Count == 0)
            {
                throw new ArgumentException("Список классов пуст");
            }
            AllowedClasses = list;
            Console.WriteLine($"Создано оружие: {Name}");
        }

        public Weapon(Weapon other)
        {
            Name = other.Name;
            DamageType = other.DamageType;
            MaxDurability = other.MaxDurability;
            BonusCrit = other.BonusCrit;
            BonusCritChance = other.BonusCritChance;
            Damage = other.Damage;
            Durability = other.Durability;
            AllowedClasses = other.AllowedClasses.ToList();
        }
        
        public int CalculateBaseDamage(int strength)
        {
            if (IsBroken())
            {
                return 1;
            }
            return Damage + strength;
        }

        public bool Use()
        {
            if (Durability > 0)
            {
                Durability--;
                return true;
            }
            else
            {
                Console.WriteLine("Ваше оружие сломано!");
                return false;
            }
        }

        public bool IsBroken()
        {
            return Durability <= 0;
        }

        public override string ToString()
        {
            return $"Оружие:             {Name}\n" +
                   $"Урон:               {Damage}\n" +
                   $"Тип урона:          {DamageTypeToString()}\n" +
                   $"Прочность:          {Durability} из {MaxDurability}\n" +
                   $"Бонус к крит урону: {BonusCrit}\n" +
                   $"Бонус к крит шансу: {BonusCritChance}";
        }

        private string DamageTypeToString()
        {
            return DamageType switch
            {
                DamageType.Physical => "физический",
                DamageType.Magical => "магический",
                _ => "неизвестный"
            };
        }

        public bool IsAllowedFor(CharacterClass c) => AllowedClasses.Contains(c);

        public static bool operator ==(Weapon? left, Weapon? right)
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

        public static bool operator !=(Weapon? left, Weapon? right) => !(left == right);

        public bool Equals(Weapon? other)
        {
            if (other is null)
            {
                return false;
            }
            return Name == other.Name && DamageType == other.DamageType;
        }

        public override bool Equals(object? obj) => Equals(obj as Weapon);
        public override int GetHashCode() => HashCode.Combine(Name, DamageType);

        public int CompareTo(Weapon? other)
        {
            if (other is null)
            {
                return 1;
            }
            int cmp = string.Compare(Name, other.Name, StringComparison.CurrentCulture);
            return cmp != 0 ? cmp : DamageType.CompareTo(other.DamageType);
        }
    }
}