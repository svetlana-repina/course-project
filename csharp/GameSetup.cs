using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public static class GameSetup
    {
        private static readonly Random _random = new();

        public static List<Weapon> CreateWeaponArsenal() => new()
        {
            new Weapon("Двуручный меч", 18, DamageType.Physical, 100, 0.20, 5.0, new[] { CharacterClass.Warrior }),
            new Weapon("Боевой топор", 15, DamageType.Physical, 100, 0.30, 7.0, new[] { CharacterClass.Warrior }),
            new Weapon("Посох тайной магии", 14, DamageType.Magical, 100, 0.25, 6.0, new[] { CharacterClass.Mage, CharacterClass.Priest }),
            new Weapon("Жезл света", 11, DamageType.Magical, 100, 0.15, 8.0, new[] { CharacterClass.Priest }),
            new Weapon("Парные кинжалы", 9, DamageType.Physical, 100, 0.30, 10.0, new[] { CharacterClass.Rogue }),
            new Weapon("Короткий клинок", 11, DamageType.Physical, 100, 0.20, 7.0, new[] { CharacterClass.Rogue, CharacterClass.Warrior })
        };

        public static List<Armor> CreateArmorArsenal() => new()
        {
            new Armor("Латный доспех", 12, 4, 100, new[] { CharacterClass.Warrior }),
            new Armor("Кольчуга", 8, 2, 100, new[] { CharacterClass.Warrior, CharacterClass.Priest }),
            new Armor("Кожаный доспех", 5, 0, 100, new[] { CharacterClass.Rogue, CharacterClass.Warrior }),
            new Armor("Лёгкая роба мага", 3, 0, 100, new[] { CharacterClass.Mage, CharacterClass.Priest }),
            new Armor("Одеяние жреца", 4, 0, 100, new[] { CharacterClass.Priest })
        };

        private static int ReadIntInRange(string prompt, int minVal, int maxVal)
        {
            while (true)
            {
                Console.Write($"{prompt} [{minVal}..{maxVal}]: ");
                if (int.TryParse(Console.ReadLine(), out int value) && value >= minVal && value <= maxVal)
                {
                    return value;
                }
                Console.WriteLine($"Введите целое число от {minVal} до {maxVal}.");
            }
        }

        private static string ReadNonEmptyLine(string prompt)
        {
            while (true)
            {
                Console.Write(prompt);
                string? input = Console.ReadLine();
                if (!string.IsNullOrWhiteSpace(input))
                {
                    return input.Trim();
                }
                Console.WriteLine("Строка не может быть пустой.");
            }
        }

        private static BaseCharacter BuildCharacter(
            CharacterClass heroClass, string name, int maxHealth, int classStat, Weapon weapon, Armor armor) => heroClass switch
        {
            CharacterClass.Warrior => new Warrior(name, maxHealth, weapon, armor, classStat),
            CharacterClass.Mage    => new Mage(name, maxHealth, weapon, armor, classStat),
            CharacterClass.Priest  => new Priest(name, maxHealth, weapon, armor, classStat),
            CharacterClass.Rogue   => new Rogue(name, maxHealth, weapon, armor, classStat),
            _                      => throw new ArgumentOutOfRangeException(nameof(heroClass))
        };

        public static BaseCharacter CreateCharacterFromConsole(string playerLabel)
        {
            Console.WriteLine($"\n=== Создание персонажа ({playerLabel}) ===");
            string name = ReadNonEmptyLine("Введите имя персонажа: ");

            Console.WriteLine("\nВыберите класс:");
            for (int i = 0; i < 4; i++)
            {
                var c = (CharacterClass)i;
                var st = c.GetBaseStats();
                Console.WriteLine($"{i + 1}. {c.ClassToString()} (Сила: {st.Strength}, Ловкость: {st.Agility}, Защита: {st.Defense}, Интеллект: {st.Intelligence})");
            }
            var chosenClass = (CharacterClass)(ReadIntInRange("Номер класса", 1, 4) - 1);

            int maxHealth = ReadIntInRange("Введите максимальное здоровье (HP)", 80, 200);
            int classStat = chosenClass switch
            {
                CharacterClass.Warrior => ReadIntInRange("Введите начальную ярость воина", 0, 30),
                CharacterClass.Mage or CharacterClass.Priest => ReadIntInRange("Введите максимальный запас маны", 20, 100),
                CharacterClass.Rogue => ReadIntInRange("Введите урон от яда разбойника", 1, 12),
                _ => 0
            };

            var weapons = CreateWeaponArsenal();
            Weapon? chosenWeapon = null;
            while (chosenWeapon == null)
            {
                Console.WriteLine("\nДоступный арсенал оружия:");
                for (int i = 0; i < weapons.Count; i++)
                {
                    var w = weapons[i];
                    string classes = string.Join(", ", w.AllowedClasses.Select(c => c.ClassToString()));
                    Console.WriteLine($"{i + 1}. {w.Name} | Урон: {w.Damage} | Крит: +{w.BonusCrit} (шанс +{w.BonusCritChance}%) | Классы: {classes}");
                }
                int wIdx = ReadIntInRange("Выберите оружие", 1, weapons.Count) - 1;
                if (!weapons[wIdx].IsAllowedFor(chosenClass))
                {
                    Console.WriteLine($"Ошибка: оружие \"{weapons[wIdx].Name}\" не подходит классу {chosenClass.ClassToString()}! Выберите другое.");
                    continue;
                }
                chosenWeapon = new Weapon(weapons[wIdx]);
            }

            var armors = CreateArmorArsenal();
            Armor? chosenArmor = null;
            while (chosenArmor == null)
            {
                Console.WriteLine("\nДоступная броня:");
                for (int i = 0; i < armors.Count; i++)
                {
                    var a = armors[i];
                    string classes = string.Join(", ", a.AllowedClasses.Select(c => c.ClassToString()));
                    Console.WriteLine($"{i + 1}. {a.Name} | Защита: +{a.DefenseBonus} | Штраф ловкости: -{a.AgilityPenalty} | Классы: {classes}");
                }
                int aIdx = ReadIntInRange("Выберите броню", 1, armors.Count) - 1;
                if (!armors[aIdx].IsAllowedFor(chosenClass))
                {
                    Console.WriteLine($"Ошибка: броня \"{armors[aIdx].Name}\" не подходит классу {chosenClass.ClassToString()}! Выберите другую.");
                    continue;
                }
                chosenArmor = new Armor(armors[aIdx]);
            }

            return BuildCharacter(chosenClass, name, maxHealth, classStat, chosenWeapon, chosenArmor);
        }

        public static BaseCharacter CreateRandomBot(string botName)
        {
            var botClass = (CharacterClass)_random.Next(4);
            var validWeapons = CreateWeaponArsenal().Where(w => w.IsAllowedFor(botClass)).ToList();
            var validArmors = CreateArmorArsenal().Where(a => a.IsAllowedFor(botClass)).ToList();

            int maxHealth = _random.Next(100, 151);
            int classStat = botClass switch
            {
                CharacterClass.Warrior => 15,
                CharacterClass.Rogue   => 6,
                _                      => 40
            };

            return BuildCharacter(
                botClass,
                botName,
                maxHealth,
                classStat,
                new Weapon(validWeapons[_random.Next(validWeapons.Count)]),
                new Armor(validArmors[_random.Next(validArmors.Count)]));
        }
    }
}