using System;

namespace RpgBattleSystem
{
    public sealed class Rogue : BaseCharacter
    {
        private const int StaminaAttackCost = 3;
        private const int StaminaSkillCost = 10;

        public int PoisonDamage { get; }

        public Rogue(string name, int maxHealth, Weapon weapon, Armor armor, int poisonDamage)
            : base(name, maxHealth, 
            CharacterClass.Rogue.GetBaseStats().Strength,
            CharacterClass.Rogue.GetBaseStats().MaxStamina,
            CharacterClass.Rogue.GetBaseStats().Agility,
            CharacterClass.Rogue.GetBaseStats().Defense,
            CharacterClass.Rogue.GetBaseStats().Intelligence,
            CharacterClass.Rogue.GetBaseStats().Crit,
            CharacterClass.Rogue.GetBaseStats().CritChance, 
            weapon, armor, CharacterClass.Rogue)
        {
            if (poisonDamage < 0)
            {
                throw new InvalidCharacterParameter("poisonDamage", poisonDamage);
            }
            PoisonDamage = poisonDamage;
        }

        private Rogue(Rogue other) : base(other)
        {
            PoisonDamage = other.PoisonDamage;
        }

        public Rogue ShallowCopy() => (Rogue)MemberwiseClone();

        public override int Attack(BaseCharacter target)
        {
            if (!IsAlive()) throw new CharacterIsDead(Name);
            if (!target.IsAlive()) throw new CharacterIsDead(target.Name);

            int totalDealtDamage = 0;
            bool anyCrit = false;

            for (int i = 0; i < 2; i++)
            {
                if (!SpendStamina(StaminaAttackCost))
                    throw new NotEnoughStamina(Name, StaminaAttackCost, Stamina);

                int baseDamage = Weapon.CalculateBaseDamage(Strength);
                int finalDamage = ApplyCrit(baseDamage);
                if (finalDamage > baseDamage) anyCrit = true;

                totalDealtDamage += target.TakeDamage(finalDamage, silentDodge: true);
                Weapon.Use();
            }

            BattleLog.LogAttack(this, target, totalDealtDamage, anyCrit);
            if (totalDealtDamage == 0)
            {
                Console.WriteLine($"{target.Name} уклонился или полностью заблокировал двойной удар {Name}!");
            }
            else
            {
                Console.WriteLine($"{Name} наносит двойной удар клинками по {target.Name} и наносит суммарно {totalDealtDamage} урона{(anyCrit ? " (КРИТ!)" : "")}");
            }

            return totalDealtDamage;
        }

        public override void UseSkill(BaseCharacter target)
        {
            if (!IsAlive()) throw new CharacterIsDead(Name);
            if (!target.IsAlive()) throw new CharacterIsDead(target.Name);
            if (!SpendStamina(StaminaSkillCost))
                throw new NotEnoughStamina(Name, StaminaSkillCost, Stamina);

            int totalDealtDamage = 0;
            bool anyCrit = false;

            for (int i = 0; i < 2; i++)
            {
                int baseDamage = Weapon.CalculateBaseDamage(Strength);
                int skillDamage = ApplyCrit(baseDamage) + PoisonDamage;
                if (skillDamage > baseDamage + PoisonDamage) anyCrit = true;

                totalDealtDamage += target.TakeDamage(skillDamage, silentDodge: true);
                Weapon.Use();
            }

            BattleLog.LogAttack(this, target, totalDealtDamage, anyCrit);
            if (totalDealtDamage == 0)
            {
                Console.WriteLine($"{target.Name} уклонился или полностью заблокировал ядовитый выпад {Name}!");
            }
            else
            {
                Console.WriteLine($"{Name} использует навык (двойной ядовитый удар) против {target.Name} и наносит суммарно {totalDealtDamage} урона{(anyCrit ? " (КРИТ!)" : "")}");
            }
        }

        public override void SkipTurn()
        {
            RestoreStamina(StaminaAttackCost);
            Console.WriteLine($"{Name} пропускает ход и восстанавливает часть энергии");
        }

        public override BaseCharacter Clone() => new Rogue(this);

        public override string Describe() => base.Describe() + $"Урон от яда:             {PoisonDamage}\n";
    }
}