using System;
using static System.Math;

namespace RpgBattleSystem
{
    public sealed class Warrior : BaseCharacter
    {
        private const int RagePerAttack = 5;
        private const int MaxRage = 100;
        private const int StaminaAttackCost = 3;
        private const int StaminaSkillCost = 10;

        public int Rage { get; private set; }

        public Warrior(string name, int maxHealth, Weapon weapon, Armor armor, int rage)
            : base(name, maxHealth, 
            CharacterClass.Warrior.GetBaseStats().Strength,
            CharacterClass.Warrior.GetBaseStats().MaxStamina,
            CharacterClass.Warrior.GetBaseStats().Agility,
            CharacterClass.Warrior.GetBaseStats().Defense,
            CharacterClass.Warrior.GetBaseStats().Intelligence,
            CharacterClass.Warrior.GetBaseStats().Crit,
            CharacterClass.Warrior.GetBaseStats().CritChance, 
            weapon, armor, CharacterClass.Warrior)
        {
            if (rage < 0)
            {
                throw new InvalidCharacterParameter("rage", rage);
            }
            if (rage > MaxRage)
            {
                throw new InvalidCharacterParameter("rage", rage);
            }
            Rage = rage;
            Console.WriteLine($"Создан воин: {Name}");
        }

        private Warrior(Warrior other) : base(other)
        {
            Rage = other.Rage;
            Console.WriteLine($"Создана копия воина: {Name}");
        }

        public Warrior ShallowCopy() => (Warrior)MemberwiseClone();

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
            if (!SpendStamina(StaminaAttackCost))
            {
                throw new NotEnoughStamina(Name, StaminaAttackCost, Stamina);
            }

            int rageBonus = (int)(Rage * 0.1);
            int baseDamage = Weapon.CalculateBaseDamage(Strength) + rageBonus;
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

            Rage = Min(Rage + RagePerAttack, MaxRage);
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
            if (!SpendStamina(StaminaSkillCost))
            {
                throw new NotEnoughStamina(Name, StaminaSkillCost, Stamina);
            }

            int doubleDamage = Weapon.CalculateBaseDamage(Strength) * 2;
            int finalDamage = ApplyCrit(doubleDamage);
            bool isCrit = finalDamage > doubleDamage;
            int dealtDamage = target.TakeDamage(finalDamage);
            BattleLog.LogAttack(this, target, dealtDamage, isCrit);
            Weapon.Use();

            Console.Write($"{Name} использует навык на {target.Name} и наносит двойной урон ({dealtDamage})");
            if (isCrit) 
            {
                Console.Write("(КРИТ)");
            }
            Console.WriteLine();
            Rage = Min(Rage + 2 * RagePerAttack, MaxRage);
        }

        public override void SkipTurn()
        {
            RestoreStamina(StaminaAttackCost);
            Rage = Max(Rage - RagePerAttack, 0);
            Console.WriteLine($"{Name} пропускает ход, восстанавливает часть энергии и становится немного спокойнее");
        }

        public override BaseCharacter Clone() => new Warrior(this);

        public override string Describe() => base.Describe() + $"Ярость:                  {Rage}/{MaxRage}\n";

        public new string GetKind() => "воин";
    }
}