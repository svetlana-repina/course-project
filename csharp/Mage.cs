using System;
using static System.Math;

namespace RpgBattleSystem
{
    public sealed class Mage : BaseCharacter, IManaUser
    {
        private const int ManaAttackCost = 5;
        private const int ManaSkillCost = 20;

        public int Mana { get; private set; }
        public int MaxMana { get; }

        public Mage(string name, int maxHealth, Weapon weapon, Armor armor, int maxMana)
            : base(name, maxHealth, 
            CharacterClass.Mage.GetBaseStats().Strength,
            CharacterClass.Mage.GetBaseStats().MaxStamina,
            CharacterClass.Mage.GetBaseStats().Agility,
            CharacterClass.Mage.GetBaseStats().Defense,
            CharacterClass.Mage.GetBaseStats().Intelligence,
            CharacterClass.Mage.GetBaseStats().Crit,
            CharacterClass.Mage.GetBaseStats().CritChance, 
            weapon, armor, CharacterClass.Mage)
        {
            if (maxMana <= 0)
            {
                throw new InvalidCharacterParameter("maxMana", maxMana);
            }
            Mana = maxMana;
            MaxMana = maxMana;
        }

        private Mage(Mage other) : base(other)
        {
            Mana = other.Mana;
            MaxMana = other.MaxMana;
        }

        public Mage ShallowCopy() => (Mage)MemberwiseClone();

        public override int Attack(BaseCharacter target)
        {
            if (!IsAlive())
            {
                throw new CharacterIsDead(Name);
            }
            if (!target.IsAlive())
            {
                throw new CharacterIsDead(target.Name);
            }
            if (Mana < ManaAttackCost)
            {
                throw new NotEnoughMana(Name, ManaAttackCost, Mana);
            }

            SpendMana(ManaAttackCost);
            int intelligenceBonus = (int)Math.Round(Intelligence / 1.5);
            int baseDamage = Weapon.CalculateBaseDamage(Strength) + intelligenceBonus;
            int finalDamage = ApplyCrit(baseDamage);
            bool isCrit = (finalDamage > baseDamage);
            int dealtDamage = target.TakeDamage(finalDamage);
            BattleLog.LogAttack(this, target, dealtDamage, isCrit);
            Weapon.Use();

            Console.Write($"{Name} атакует {target.Name}");
            if (isCrit)
            {
                Console.WriteLine($" и наносит критический удар(x{GetTotalCrit()}) {dealtDamage}");
            }
            else
            {
                Console.WriteLine($" и наносит {dealtDamage} урона.");
            }

            return dealtDamage;
        }

        public override void UseSkill(BaseCharacter target)
        {
            if (!IsAlive())
            {
                throw new CharacterIsDead(Name);
            }
            if (!target.IsAlive())
            {
                throw new CharacterIsDead(target.Name);
            }
            if (Mana < ManaSkillCost)
            {
                throw new NotEnoughMana(Name, ManaSkillCost, Mana);
            }

            SpendMana(ManaSkillCost);
            int skillDamage = Intelligence * 2;
            int finalDamage = ApplyCrit(skillDamage);
            bool isCrit = (finalDamage > skillDamage);
            int dealtDamage = target.TakeDamage(finalDamage);
            BattleLog.LogAttack(this, target, dealtDamage, isCrit);
            
            Console.Write($"{Name} использует навык, бросает огненный шар в {target.Name} и наносит {dealtDamage} урона");
            if (isCrit)
            {
                Console.Write(" (КРИТ!)");
            }
            Console.WriteLine();
        }

        public override void SkipTurn()
        {
            RestoreMana(ManaAttackCost);
            Console.WriteLine($"{Name} пропускает ход и восстанавливает часть маны");
        }

        public override BaseCharacter Clone() => new Mage(this);

        public override string Describe() => base.Describe() + $"Мана:                    {Mana}/{MaxMana}\n";

        public bool SpendMana(int amount)
        {
            if (amount < 0 || Mana < amount) return false;
            Mana -= amount;
            return true;
        }

        public void RestoreMana(int amount)
        {
            if (amount > 0)
            {
                Mana = Min(Mana + amount, MaxMana);
            }
        }
    }
}