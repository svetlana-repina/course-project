using System;

namespace RpgBattleSystem
{
    public abstract class BaseCharacter : IComparable<BaseCharacter>
    {
        private static int _count = 0;
        private static readonly Random _random = new Random();

        public string Name { get; }
        public int Health { get; private set; }
        public int MaxHealth { get; }
        public int Strength { get; }
        public int Stamina { get; private set; }
        public int MaxStamina { get; }
        public int Agility { get; }
        public int Defense { get; }
        public int Intelligence { get; }
        public double Crit { get; }
        public double CritChance { get; }
        public Weapon Weapon { get; }
        public Armor Armor { get; }
        public CharacterClass Class { get; }

        protected BaseCharacter()
            : this("Безымянный", 100, 3, 25, 5, 0, 3, 1.0, 0.0, new Weapon(), new Armor(), CharacterClass.Warrior)
        {
             Console.WriteLine($"Создан персонаж по умолчанию: {Name}");
        }

        protected BaseCharacter(string name, int maxHealth, int strength, int maxStamina, int agility, 
                                int defense, int intelligence, double crit, double critChance, 
                                Weapon weapon, Armor armor, CharacterClass ownerClass)
        {
            Name = name;
            if (maxHealth <= 0)
            {
                throw new InvalidCharacterParameter("maxHealth", maxHealth);
            }
            if (strength < 0)
            {
                throw new InvalidCharacterParameter("strength", strength);
            }
            if (maxStamina < 0)
            {
                throw new InvalidCharacterParameter("maxStamina", maxStamina);
            }
            if (agility < 0)
            {
                throw new InvalidCharacterParameter("agility", agility);
            }
            if (defense < 0)
            {
                throw new InvalidCharacterParameter("defense", defense);
            }
            if (intelligence < 0)
            {
                throw new InvalidCharacterParameter("intelligence", intelligence);
            }
            if (crit < 1.0)
            {
                throw new InvalidCharacterParameter("crit", crit);
            }
            if (critChance < 0.0 || critChance > 100.0)
            {
                throw new InvalidCharacterParameter("critChance", critChance);
            }
            if (weapon == null || !weapon.IsAllowedFor(ownerClass))
            {
                throw new InvalidEquipment(weapon?.Name ?? "Без оружия", ownerClass);
            }
            if (armor == null || !armor.IsAllowedFor(ownerClass))
            {
                throw new InvalidEquipment(armor?.Name ?? "Без брони", ownerClass);
            }
            Health = maxHealth;
            MaxHealth = maxHealth;
            Strength = strength;
            Stamina = maxStamina;
            MaxStamina = maxStamina;
            Agility = agility;
            Defense = defense;
            Intelligence = intelligence;
            Crit = crit;
            CritChance = critChance;
            Weapon = weapon;
            Armor = armor;
            Class = ownerClass;
            _count++;
        }

        protected BaseCharacter(BaseCharacter other)
        {
            Name = other.Name;
            Health = other.Health;
            MaxHealth = other.MaxHealth;
            Strength = other.Strength;
            Stamina = other.Stamina;
            MaxStamina = other.MaxStamina;
            Agility = other.Agility;
            Defense = other.Defense;
            Intelligence = other.Intelligence;
            Crit = other.Crit;
            CritChance = other.CritChance;
            Weapon = new Weapon(other.Weapon);
            Armor = new Armor(other.Armor);
            Class = other.Class;
            _count++;
        }

        public abstract int Attack(BaseCharacter target);
        public abstract void UseSkill(BaseCharacter target);
        public abstract BaseCharacter Clone();
        public abstract void SkipTurn();

        public virtual string Describe()
        {
            return $"{Name} [{Class.ClassToString()}]\n" +
            $"Здоровье:                {Health}/{MaxHealth}\n" +
            $"Выносливость:            {Stamina}/{MaxStamina}\n" +
            $"Ловкость:                {GetEffectiveAgility()} (базовая: {Agility})\n" +
            $"Защита:                  {Defense}\n" +
            $"Интеллект:               {Intelligence}\n" +
            $"Критический урон:       x{GetTotalCrit():F2}\n" +
            $"Шанс критического удара: {GetTotalCritChance():F1}%\n";
        }


        public double GetTotalCrit() => Crit + (Weapon?.BonusCrit ?? 0.0);

        public double GetTotalCritChance()
        {
            double total = CritChance + (Weapon?.BonusCritChance ?? 0.0);
            return total > 100.0 ? 100.0 : total;
        }

        public int TakeDamage(int amount, bool silentDodge = false)
        {
            if (amount < 0)
            {
                Console.WriteLine("Ошибка! Урон не может быть отрицательным.");
                return 0;
            }

            double dodgeChance = Math.Min(50.0, GetEffectiveAgility() * 1.5);
            if (_random.NextDouble() * 100.0 < dodgeChance)
            {
                if (!silentDodge)
                {
                    Console.WriteLine($"{Name} уклоняется от атаки!");
                }
                return 0;
            }

            if (Armor != null && !Armor.IsBroken())
            {
                amount = Armor.ReduceDamage(amount);
                Armor.Use();
            }

            int reducedHealth = Math.Max(amount - Defense, 0);
            if (reducedHealth > Health)
            {
                reducedHealth = Health;
            }
            Health -= reducedHealth;
            return reducedHealth;
        }

        public void Heal(int amount)
        {
            if (!IsAlive())
            {
                throw new CharacterIsDead(Name);
            }
            if (amount <= 0)
            {
                Console.WriteLine("Ошибка! Лечение должно быть больше 0.");
                return;
            }
            Health += amount;
            if (Health > MaxHealth)
            {
                Health = MaxHealth;
            }
            Console.WriteLine($"{Name} восстановил часть здоровья. Текущее здоровье: {Health}/{MaxHealth}");
        }

        public bool IsAlive() => Health > 0;

        public static int GetCount() => _count;

        public override bool Equals(object obj)
        {
            if (obj is not BaseCharacter other) 
            {
                return false;
            }
            return Name == other.Name
            && Health == other.Health
            && MaxHealth == other.MaxHealth
            && Strength == other.Strength
            && Stamina == other.Stamina
            && MaxStamina == other.MaxStamina
            && Agility == other.Agility
            && Defense == other.Defense
            && Intelligence == other.Intelligence
            && Crit == other.Crit
            && CritChance == other.CritChance
            && Weapon?.Name == other.Weapon?.Name
            && Weapon?.Durability == other.Weapon?.Durability;
        }

        public override int GetHashCode()
        {
            var hash = new HashCode();
            hash.Add(Name);
            hash.Add(Health);
            hash.Add(MaxHealth);
            hash.Add(Strength);
            hash.Add(Stamina);
            hash.Add(MaxStamina);
            hash.Add(Agility);
            hash.Add(Defense);
            hash.Add(Intelligence);
            hash.Add(Crit);
            hash.Add(CritChance);
            hash.Add(Weapon?.Name);
            hash.Add(Weapon?.Durability);
            return hash.ToHashCode();
        }

        public int CompareTo(BaseCharacter other)
        {
            if (other == null)
            {
                return 1;
            }
            return string.Compare(Name, other.Name, StringComparison.CurrentCulture);
        }

        public string GetKind() => "персонаж";

        public int GetEffectiveAgility()
        {
            int penalty = (Armor != null && !Armor.IsBroken()) ? Armor.AgilityPenalty : 0;
            return Math.Max(0, Agility - penalty);
        }

        protected bool SpendStamina(int amount)
        {
            if (amount < 0 || amount > Stamina) 
            {
                return false;
            }
            Stamina -= amount;
            return true;
        }

        protected void RestoreStamina(int amount)
        {
            if (amount > 0) 
            {
                Stamina = Math.Min(MaxStamina, Stamina + amount);
            }
        }

        protected bool IsCrit() => _random.NextDouble() * 100.0 < GetTotalCritChance();

        protected int ApplyCrit(int baseDamage) => IsCrit() ? (int)Math.Round(baseDamage * GetTotalCrit()) : baseDamage;

        public override string ToString() => Describe();
    }
}