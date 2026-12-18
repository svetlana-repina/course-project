using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using RpgBattleSystem;

class Program
{
    static void PrintContainer<T>(IEnumerable<T> container)
    {
        foreach (var item in container)
        {
            Console.Write($"{item} ");
        }
        Console.WriteLine();
    }

    static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        var fighters = new List<BaseCharacter>
        {
            new Warrior("Воин", 150,
                new Weapon("Меч", 15, DamageType.Physical, 100, 0.2, 2.5,
                    new[] { CharacterClass.Warrior }),
                new Armor("Тяжёлый доспех", 15, 10, 100,
                    new[] { CharacterClass.Warrior }),
                10),

            new Mage("Маг", 100,
                new Weapon("Посох", 12, DamageType.Magical, 100, 0.25, 3.0,
                    new[] { CharacterClass.Mage, CharacterClass.Priest }),
                new Armor("Лёгкая роба", 5, 0, 100,
                    new[] { CharacterClass.Mage, CharacterClass.Priest }),
                35),

            new Rogue("Разбойник", 110,
                new Weapon("Кинжал", 7, DamageType.Physical, 100, 0.15, 2.0,
                    new[] { CharacterClass.Rogue }),
                new Armor("Лёгкая кожа", 5, 0, 100,
                    new[] { CharacterClass.Rogue }),
                5),

            new Priest("Жрец", 90,
                new Weapon("Посох света", 10, DamageType.Magical, 100, 0.20, 2.5,
                    new[] { CharacterClass.Priest }),
                new Armor("Одеяние жреца", 5, 0, 100,
                    new[] { CharacterClass.Priest }),
                25)
        };

        var arsenal = new List<Weapon>
        {
            new Weapon("Двуручный меч", 18, DamageType.Physical, 100, 0.2, 2.5,
                new[] { CharacterClass.Warrior }),
            new Weapon("Парные клинки", 9, DamageType.Physical, 100, 0.2, 3.0,
                new[] { CharacterClass.Rogue }),
            new Weapon("Посох тайной магии", 14, DamageType.Magical, 100, 0.25, 3.0,
                new[] { CharacterClass.Mage, CharacterClass.Priest })
        };

        Console.WriteLine("\n========= АЛГОРИТМ СОРТИРОВКИ И ПОИСКА =========");
        var found = Finder.Find(fighters, "Маг");
        if (found != null)
        {
            Console.WriteLine($"Поиск бойца через FirstOrDefault: {found.Name}");
        }
        Console.WriteLine("Оружие, подходящее магам, из всего арсенала:");
        ReadOnlySpan<Weapon> arsenalSpan = CollectionsMarshal.AsSpan(arsenal);
        Finder.PrintWeaponsForClass(arsenalSpan, CharacterClass.Mage);
        Console.WriteLine("Оружие, подходящее магам, из первых двух предметов арсенала:");
        Finder.PrintWeaponsForClass(arsenalSpan.Slice(0, 2), CharacterClass.Mage);

        Console.WriteLine("\n--- MinBy, MaxBy, Any ---");
        var minHp = fighters.MinBy(f => f.Health);
        var maxHp = fighters.MaxBy(f => f.Health);
        Console.WriteLine($"Минимальное HP: {minHp?.Name} ({minHp?.Health})");
        Console.WriteLine($"Максимальное HP: {maxHp?.Name} ({maxHp?.Health})");

        bool hasAgile = fighters.Any(f => f.Agility >= 15);
        Console.WriteLine($"Есть боец с ловкостью >= 15: {hasAgile}");

        Console.WriteLine("\n--- Sort (по возрастанию здоровья) ---");
        fighters.Sort((a, b) => a.Health.CompareTo(b.Health));
        Console.WriteLine($"После сортировки по HP первый: {fighters[0].Name}");

        Console.WriteLine("\n--- ToList, Where().ToList, RemoveAll ---");
        var copiedRefs = fighters.ToList();
        var tanksOnly = fighters.Where(f => f.Health >= 110).ToList();
        Console.WriteLine($"Бойцов с HP >= 110 (Where): {tanksOnly.Count}");

        copiedRefs.RemoveAll(f => f.Health < 100);
        Console.WriteLine($"Осталось после RemoveAll (HP >= 100): {copiedRefs.Count}");

        Console.WriteLine("\n--- LINQ Where + Select ---");
        Console.Write("Имена бойцов с HP > 95 (Where | Select): ");
        var healthyNames = fighters
            .Where(f => f.Health > 95)
            .Select(f => f.Name);
        foreach (string name in healthyNames)
        {
            Console.Write($"{name}; ");
        }
        Console.WriteLine();

        Console.WriteLine("\n========= ЗАХВАТ ПЕРЕМЕННЫХ В ЛЯМБДЕ =========");
        int hpLimit = 100;
        Func<BaseCharacter, bool> countByLimit = f => f.Health > hpLimit;
        Console.WriteLine($"При hpLimit = 100: {fighters.Count(countByLimit)}");
        hpLimit = 120;
        Console.WriteLine($"После изменения hpLimit -> 120: {fighters.Count(countByLimit)}");

        Console.WriteLine("\n========= ОБОБЩЁННЫЙ МЕТОД (АНАЛОГ ОБОБЩЁННОЙ ЛЯМБДЫ) =========");
        var hpValues = fighters.Select(f => f.Health).ToList();
        var tags = new LinkedList<string>(new[] { "Дуэль", "1 на 1", "C#" });
        tags.Remove("1 на 1");
        Console.Write("Обобщённый метод (HP): ");
        PrintContainer(hpValues);
        Console.Write("Обобщённый метод (теги): ");
        PrintContainer(tags);

        Console.WriteLine("\n========= FUNC + ABSTRACT RECORD И SWITCH =========");
        BattleLog.SetTitle("Бой Воина и Мага");
        var hero1 = fighters[3].Clone();
        var hero2 = fighters[1].Clone();

        var battle = new Battle(hero1, hero2,
            new RandomActionChooser(),
            new RandomActionChooser());

        Console.WriteLine("Задаём тактику бота через лямбду в Func: сначала агрессивная (навык):");
        battle.BotTactic = _ => ActionType.Skill;
        battle.PerformTurn();
        battle.PerformTurn();

        Console.WriteLine("Меняем тактику бота другой лямбдой: осторожная (обычная атака):");
        battle.BotTactic = _ => ActionType.Attack;
        battle.PerformTurn();
        battle.PerformTurn();

        Console.WriteLine($"Ранний ход (<= 5): {battle.IsEarlyTurn(5)}");
        BattleLog.PrintBattleLog();
    }
}