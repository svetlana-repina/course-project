using System;
using System.Collections.Generic;
using RpgBattleSystem;

class Program
{
    static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        Console.WriteLine("\n========= ПЕРЕГРУЗКА ФУНКЦИЙ: =========");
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
                35)
        };

        Console.WriteLine($"Find(fighters, \"Маг\"): {Finder.Find(fighters, "Маг")?.Name ?? "null"}");
        Console.WriteLine($"Find(fighters, 0): {Finder.Find(fighters, 0)?.Name ?? "null"}");
        Console.WriteLine($"Find(fighters, \"Паладин\"): {Finder.Find(fighters, "Паладин")?.Name ?? "null"}");
        
        Console.WriteLine("\n========= ПЕРЕГРУЗКА ОПЕРАТОРОВ: =========");
        Console.WriteLine("--- Damage: ---");
        var baseDmg = new Damage(10, DamageType.Physical);
        var bonus = new Damage(5,  DamageType.Physical);
        var total = baseDmg + bonus;
        var crit = total * 2.0;

        Console.WriteLine($"base + bonus = {total}");
        Console.WriteLine($"total * 2.0  = {crit}");
        Console.WriteLine($"base < total = {baseDmg.CompareTo(total) < 0}");
        Console.WriteLine($"base == Damage(10, Physical) = {baseDmg == new Damage(10, DamageType.Physical)}");
        Console.WriteLine($"base == Damage(10, Magical)  = {baseDmg == new Damage(10, DamageType.Magical)}");

        try
        {
            var physical = new Damage(10, DamageType.Physical);
            var magical  = new Damage(5,  DamageType.Magical);
            var _ = physical + magical;
        }
        catch (InvalidOperationException error)
        {
            Console.WriteLine($"Перехвачено: {error.Message}");
        }
        
        Console.WriteLine("\n--- Armor: ---");
        var light = new Armor("Лёгкая роба", 5, 0, 100,
            new[] { CharacterClass.Mage });
        var heavy = new Armor("Тяжёлый доспех", 15, 10, 100,
            new[] { CharacterClass.Warrior });

        Console.WriteLine($"light < heavy = {light.CompareTo(heavy) < 0}");
        Console.WriteLine($"light == Armor(Лёгкая роба, 5) = {light == new Armor("Лёгкая роба", 5, 0, 100, new[] { CharacterClass.Mage })}");

        Console.WriteLine("\n--- Weapon: ---");
        var sword = new Weapon("Меч", 15, DamageType.Physical, 100, 0.2, 2.5,
        new[] { CharacterClass.Warrior });
        var sword2 = new Weapon(sword);
        var staff = new Weapon("Посох", 12, DamageType.Magical, 100, 0.25, 3.0, 
        new[] { CharacterClass.Mage });

        Console.WriteLine($"Weapon: sword == sword2 = {sword == sword2}");
        Console.WriteLine($"Weapon: sword == staff  = {sword == staff}");
        Console.WriteLine($"Weapon: sword < staff   = {sword.CompareTo(staff) < 0}");

        Console.WriteLine("\n========= ПЕРЕОПРЕДЕЛЕНИЕ ToString(): =========");
        Console.WriteLine($"Damage: {baseDmg}");

        Console.WriteLine("\nArmor:");
        Console.WriteLine(light);
        Console.WriteLine(heavy);

        Console.WriteLine($"\nWeapon:");
        Console.WriteLine(sword);

        Console.WriteLine("\nBaseCharacter:");
        foreach (var c in fighters)
        {
            Console.WriteLine(c);
        }
        
        Console.WriteLine("\n========= INTERNAL: =========");
        var w = new Weapon("Тестовый меч", 10, DamageType.Physical, 100, 0.1, 1.0);
        Console.WriteLine($"Прочность до: {w.Durability}");
        w.Durability = 50;
        Console.WriteLine($"Прочность после: {w.Durability}");

        Console.WriteLine("\n========= ШАБЛОННАЯ ФУНКЦИЯ: =========");
        Console.WriteLine($"Percent(3, 12)    = {MathHelper.Percent(3, 12)} (int)");
        Console.WriteLine($"Percent(1.5, 6.0) = {MathHelper.Percent(1.5, 6.0)} (double)");

        Console.WriteLine("\n========= ШАБЛОННЫЙ КЛАСС: =========");
        var queue = new TurnQueue<BaseCharacter>();
        queue.Add(new Warrior("Воин1", 150,
            new Weapon("Меч", 15, DamageType.Physical, 100, 0.2, 2.5, new[] { CharacterClass.Warrior }),
            new Armor("Тяжёлый", 15, 10, 100, new[] { CharacterClass.Warrior }), 10));
        queue.Add(new Mage("Маг1", 100,
            new Weapon("Посох", 12, DamageType.Magical, 100, 0.25, 3.0, new[] { CharacterClass.Mage }),
            new Armor("Роба", 5, 0, 100, new[] { CharacterClass.Mage }), 35));
        queue.Add(new Rogue("Разбойник1", 110,
            new Weapon("Кинжал", 7, DamageType.Physical, 100, 0.15, 2.0, new[] { CharacterClass.Rogue }),
            new Armor("Кожа", 5, 0, 100, new[] { CharacterClass.Rogue }), 5));
        queue.Add(new Priest("Жрец1", 90,
            new Weapon("Посох", 12, DamageType.Magical, 100, 0.25, 3.0, new[] { CharacterClass.Priest }),
            new Armor("Роба", 5, 0, 100, new[] { CharacterClass.Priest }), 20));

        for (int i = 0; i < 8; i++)
        {
            var next = queue.PopNext();
            Console.WriteLine($"  Ход {i + 1}: {next?.Name} (ловкость {next?.Agility})");
        }

        Console.WriteLine("\n========= ШАБЛОННЫЙ МЕТОД: =========");
        var warriors = new TurnQueue<Warrior>();
        warriors.Add(new Warrior("Воин2", 120,
            new Weapon("Меч", 15, DamageType.Physical, 100, 0.2, 2.5, new[] { CharacterClass.Warrior }),
            new Armor("Тяжёлый", 15, 10, 100, new[] { CharacterClass.Warrior }), 10));

        var mages = new TurnQueue<Mage>();
        mages.Add(new Mage("Маг2", 80,
            new Weapon("Посох", 12, DamageType.Magical, 100, 0.25, 3.0, new[] { CharacterClass.Mage }),
            new Armor("Роба", 5, 0, 100, new[] { CharacterClass.Mage }), 50));

        var all = new TurnQueue<BaseCharacter>();
        all.AddAllFromQueue(warriors);
        all.AddAllFromQueue(mages);
        Console.WriteLine($"Всего в общей очереди: {all.Size()}");
    }
}